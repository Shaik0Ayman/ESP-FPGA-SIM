#ifndef LOGICENGINE_H
#define LOGICENGINE_H
#ifndef LOGICENGINE_H
#define LOGICENGINE_H

#include <vector>
#include <stack>
#include <string>
#include <algorithm>
#include <cctype>
#include "driver/gpio.h"
#include "PinMap.h"

inline bool getPinValue(char var)
{
    switch (var)
    {
    case 'A':
        return gpio_get_level((gpio_num_t)26);
    case 'B':
        return gpio_get_level((gpio_num_t)27);
    case 'C':
        return gpio_get_level((gpio_num_t)25);
    case 'D':
        return gpio_get_level((gpio_num_t)33);
    case 'E':
        return gpio_get_level((gpio_num_t)32);
    case 'F':
        return gpio_get_level((gpio_num_t)35);
    case 'G':
        return gpio_get_level((gpio_num_t)34);
    default:
        return false;
    }
}

static inline void replaceAll(std::string &s, const std::string &from, const std::string &to)
{
    if (from.empty())
        return;
    size_t start_pos = 0;
    while ((start_pos = s.find(from, start_pos)) != std::string::npos)
    {
        s.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
}

static inline std::string simplify(const std::string &in)
{
    std::string expr = in;
    replaceAll(expr, "AND", "&");
    replaceAll(expr, "OR", "|");
    replaceAll(expr, "XOR", "^");
    replaceAll(expr, "NAND", "~&");
    replaceAll(expr, "NOR", "~|");
    replaceAll(expr, "XNOR", "~^");
    replaceAll(expr, "NOT", "!");
    replaceAll(expr, " ", "");
    return expr;
}

static inline int precedence(const std::string &op)
{
    if (op == "!")
        return 4;
    if (op == "&" || op == "~&")
        return 3;
    if (op == "^" || op == "~^")
        return 2;
    if (op == "|" || op == "~|")
        return 1;
    return 0;
}

static inline bool applyOp(const std::string &op, bool a, bool b = false)
{
    if (op == "&")
        return a && b;
    if (op == "|")
        return a || b;
    if (op == "^")
        return a ^ b;
    if (op == "~&")
        return !(a && b);
    if (op == "~|")
        return !(a || b);
    if (op == "~^")
        return !(a ^ b);
    return false;
}

static inline std::vector<std::string> infixToPostfix(const std::string &input)
{
    std::vector<std::string> output;
    std::stack<std::string> ops;
    std::string expr = simplify(input);
    for (size_t i = 0; i < expr.size();)
    {
        char c = expr[i];
        if (std::isalpha((unsigned char)c) || c == '0' || c == '1')
        {
            output.push_back(std::string(1, c));
            i++;
            continue;
        }
        if (c == '!')
        {
            ops.push("!");
            i++;
            continue;
        }
        if (c == '~' && i + 1 < expr.size())
        {
            std::string op = std::string("~") + expr[i + 1];
            ops.push(op);
            i += 2;
            continue;
        }
        if (c == '&' || c == '|' || c == '^')
        {
            std::string op(1, c);
            while (!ops.empty() && precedence(ops.top()) >= precedence(op))
            {
                output.push_back(ops.top());
                ops.pop();
            }
            ops.push(op);
            i++;
            continue;
        }
        if (c == '(')
        {
            ops.push("(");
            i++;
            continue;
        }
        if (c == ')')
        {
            while (!ops.empty() && ops.top() != "(")
            {
                output.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty())
                ops.pop();
            i++;
            continue;
        }
        i++;
    }
    while (!ops.empty())
    {
        output.push_back(ops.top());
        ops.pop();
    }
    return output;
}

static inline bool evaluatePostfix(const std::vector<std::string> &postfix)
{
    std::stack<bool> st;
    for (const auto &tok : postfix)
    {
        if (tok.size() == 1 && std::isalpha((unsigned char)tok[0]))
        {
            st.push(getPinValue(tok[0]));
        }
        else if (tok == "0" || tok == "1")
        {
            st.push(tok == "1");
        }
        else if (tok == "!")
        {
            if (st.empty())
                return false;
            bool a = st.top();
            st.pop();
            st.push(!a);
        }
        else
        {
            if (st.size() < 2)
                return false;
            bool b = st.top();
            st.pop();
            bool a = st.top();
            st.pop();
            st.push(applyOp(tok, a, b));
        }
    }
    return !st.empty() && st.top();
}

static inline bool evaluate(const std::string &expr) { return evaluatePostfix(infixToPostfix(expr)); }

static inline void evaluateLogic(const std::string &expr, int outPin)
{
    bool result = evaluate(expr);
    gpio_set_level((gpio_num_t)outPin, result ? 1 : 0);
}

#endif
