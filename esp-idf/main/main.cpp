#include <string>
#include <vector>
#include <cstring>
#include <esp_log.h>
#include <nvs_flash.h>
#include <esp_netif.h>
#include <esp_event.h>
#include <esp_wifi.h>
#include <esp_system.h>
#include <esp_http_server.h>
#include <cJSON.h>
#include "driver/gpio.h"

#include "PinMap.h"
#include "LogicEngine.h"
#include <string>
#include <vector>
#include <cstring>
#include <esp_log.h>
#include <nvs_flash.h>
#include <esp_netif.h>
#include <esp_event.h>
#include <esp_wifi.h>
#include <esp_system.h>
#include <esp_http_server.h>
#include <cJSON.h>
#include "driver/gpio.h"

#include "PinMap.h"
#include "LogicEngine.h"
#include "WebInterface.h"

static const char *TAG = "esp32_logicsim";

struct LogicRule
{
    int output;
    std::string expression;
};
static std::vector<LogicRule> rules;

static esp_err_t send_static(httpd_req_t *req, const char *content_type, const char *data)
{
    httpd_resp_set_type(req, content_type);
    httpd_resp_send(req, data, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

static esp_err_t root_get_handler(httpd_req_t *req) { return send_static(req, "text/html", MAIN_HTML); }
static esp_err_t css_get_handler(httpd_req_t *req) { return send_static(req, "text/css", MAIN_CSS); }
static esp_err_t js_get_handler(httpd_req_t *req) { return send_static(req, "application/javascript", MAIN_JS); }

static esp_err_t pins_get_handler(httpd_req_t *req)
{
    cJSON *root = cJSON_CreateObject();
    size_t inCount = sizeof(inputPins) / sizeof(inputPins[0]);
    for (size_t i = 0; i < inCount; ++i)
    {
        int pin = inputPins[i];
        int val = gpio_get_level((gpio_num_t)pin);
        char keyNum[8];
        snprintf(keyNum, sizeof(keyNum), "%d", pin);
        cJSON_AddNumberToObject(root, keyNum, val);
        char keyLetter[2] = {(char)('A' + i), '\0'};
        cJSON_AddNumberToObject(root, keyLetter, val);
    }
    size_t outCount = sizeof(outputPins) / sizeof(outputPins[0]);
    for (size_t i = 0; i < outCount; ++i)
    {
        int pin = outputPins[i];
        int val = gpio_get_level((gpio_num_t)pin);
        char keyNum[8];
        snprintf(keyNum, sizeof(keyNum), "%d", pin);
        cJSON_AddNumberToObject(root, keyNum, val);
    }
    char *out = cJSON_PrintUnformatted(root);
    httpd_resp_set_type(req, "application/json");
    httpd_resp_send(req, out, strlen(out));
    free(out);
    cJSON_Delete(root);
    return ESP_OK;
}

static esp_err_t update_logic_post_handler(httpd_req_t *req)
{
    int remaining = req->content_len;
    std::string body;
    body.reserve(remaining);
    const int buf_size = 512;
    char buf[buf_size];
    while (remaining > 0)
    {
        int to_read = (remaining > buf_size) ? buf_size : remaining;
        int r = httpd_req_recv(req, buf, to_read);
        if (r <= 0)
            break;
        body.append(buf, r);
        remaining -= r;
    }
    cJSON *json = cJSON_Parse(body.c_str());
    if (!json)
    {
        httpd_resp_send_500(req);
        return ESP_FAIL;
    }
    cJSON *jrules = cJSON_GetObjectItem(json, "rules");
    if (!jrules || !cJSON_IsArray(jrules))
    {
        cJSON_Delete(json);
        httpd_resp_send_400(req);
        return ESP_FAIL;
    }
    rules.clear();
    cJSON *item;
    cJSON_ArrayForEach(item, jrules)
    {
        cJSON *jout = cJSON_GetObjectItem(item, "output");
        cJSON *jexpr = cJSON_GetObjectItem(item, "expression");
        if (!jout || !jexpr)
            continue;
        LogicRule r;
        r.output = jout->valueint;
        r.expression = jexpr->valuestring ? jexpr->valuestring : std::string();
        rules.push_back(r);
    }
    cJSON_Delete(json);
    const char *resp = "Logic updated";
    httpd_resp_send(req, resp, strlen(resp));
    ESP_LOGI(TAG, "Logic updated with %d rules", (int)rules.size());
    return ESP_OK;
}

static void configure_pins()
{
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    for (int p : inputPins)
    {
        io_conf.pin_bit_mask = (1ULL << p);
        gpio_config(&io_conf);
    }
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    for (int p : outputPins)
    {
        io_conf.pin_bit_mask = (1ULL << p);
        gpio_config(&io_conf);
        gpio_set_level((gpio_num_t)p, 0);
    }
}

static void logic_task(void *arg)
{
    (void)arg;
    const TickType_t delay_ticks = pdMS_TO_TICKS(100);
    while (true)
    {
        for (const auto &r : rules)
            evaluateLogic(r.expression, r.output);
        vTaskDelay(delay_ticks);
    }
}

static httpd_handle_t start_webserver(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) == ESP_OK)
    {
        httpd_uri_t uri = {};
        uri.method = HTTP_GET;
        uri.uri = "/";
        uri.handler = root_get_handler;
        uri.user_ctx = NULL;
        httpd_register_uri_handler(server, &uri);
        uri.uri = "/style.css";
        uri.handler = css_get_handler;
        httpd_register_uri_handler(server, &uri);
        uri.uri = "/script.js";
        uri.handler = js_get_handler;
        httpd_register_uri_handler(server, &uri);
        uri.method = HTTP_GET;
        uri.uri = "/pins";
        uri.handler = pins_get_handler;
        httpd_register_uri_handler(server, &uri);
        httpd_uri_t post_uri = {};
        post_uri.method = HTTP_POST;
        post_uri.uri = "/updateLogic";
        post_uri.handler = update_logic_post_handler;
        httpd_register_uri_handler(server, &post_uri);
    }
    return server;
}

static void wifi_init_softap(void)
{
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    wifi_config_t wifi_config = {};
    strcpy((char *)wifi_config.ap.ssid, "ESP32_FPGASim");
    wifi_config.ap.ssid_len = strlen("ESP32_FPGASim");
    strcpy((char *)wifi_config.ap.password, "12345678");
    wifi_config.ap.max_connection = 4;
    wifi_config.ap.authmode = WIFI_AUTH_WPA_WPA2_PSK;
    if (strlen("12345678") == 0)
        wifi_config.ap.authmode = WIFI_AUTH_OPEN;
    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();
    ESP_LOGI(TAG, "WiFi AP started: ESP32_LogicSim");
}

extern "C" void app_main(void)
{
    esp_log_level_set(TAG, ESP_LOG_INFO);
    nvs_flash_init();
    configure_pins();
    wifi_init_softap();
    start_webserver();
    xTaskCreate(&logic_task, "logic_task", 4 * 1024, NULL, 5, NULL);
}
wifi_config_t wifi_config = {};
strcpy((char *)wifi_config.ap.ssid, "ESP32_FPGASim");
wifi_config.ap.ssid_len = strlen("ESP32_FPGASim");
strcpy((char *)wifi_config.ap.password, "12345678");
wifi_config.ap.max_connection = 4;
wifi_config.ap.authmode = WIFI_AUTH_WPA_WPA2_PSK;
if (strlen("12345678") == 0)
    wifi_config.ap.authmode = WIFI_AUTH_OPEN;

esp_wifi_set_mode(WIFI_MODE_AP);
esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
esp_wifi_start();
ESP_LOGI(TAG, "WiFi AP started: ESP32_LogicSim");
}

extern "C" void app_main(void)
{
    esp_log_level_set(TAG, ESP_LOG_INFO);
    nvs_flash_init();
    configure_pins();
    wifi_init_softap();
    start_webserver();
    xTaskCreate(&logic_task, "logic_task", 4 * 1024, NULL, 5, NULL);
}
