#ifndef LOGICENGINE_H
#define LOGICENGINE_H

#include <Arduino.h>
#include <vector>
#include <stack>
#include <string>

// assign input pin values to variables A-G
bool getPinValue(char var) {
  switch (var) {
    case 'A': return digitalRead(26);
    case 'B': return digitalRead(27);
    case 'C': return digitalRead(25);
    case 'D': return digitalRead(33);
    case 'E': return digitalRead(32);
    case 'F': return digitalRead(35);
    case 'G': return digitalRead(34);
    default:  return 0;
  }
}

// Remove dumb spaces and simplify operators
String simplify(String expr) {
  expr.replace("AND", "&");
  expr.replace("OR", "|");
  expr.replace("XOR", "^");
  expr.replace("NAND", "~&");
  expr.replace("NOR", "~|");
  expr.replace("XNOR", "~^");
  expr.replace("NOT", "!");
  expr.replace(" ", "");
  return expr;
}

// Operator precedence NAO (like the boat lol)
int precedence(String op) {
  if (op == "!") return 4;
  if (op == "&" || op == "~&") return 3;
  if (op == "^" || op == "~^") return 2;
  if (op == "|" || op == "~|") return 1;
  return 0;
}

bool applyOp(String op, bool a, bool b = false) {
  if (op == "&")  return a && b;
  if (op == "|")  return a || b;
  if (op == "^")  return a ^ b;
  if (op == "~&") return !(a && b);
  if (op == "~|") return !(a || b);
  if (op == "~^") return !(a ^ b);
  return false;
}

// Convert infix to postfix (im not good at data structures lol)
std::vector<String> infixToPostfix(String expr) {
  std::vector<String> output;
  std::stack<String> ops;

  expr = simplify(expr);
  for (int i = 0; i < expr.length();) {
    char c = expr[i];

    // Operands (A-G, 0, 1)
    if (isAlpha(c) || c == '0' || c == '1') {
      output.push_back(String(c));
      i++; 
      continue;
    }

    
    if (c == '!') {
      ops.push("!");
      i++;
      continue;
    }

    // Multi-char operators (~&, ~|, ~^)
    if (c == '~' && i + 1 < expr.length()) {
      String op = "~" + String(expr[i + 1]);
      ops.push(op);
      i += 2;
      continue;
    }

    // Single-char operators (&, |, ^)
    if (String("&|^").indexOf(c) != -1) {
      String op = String(c);
      while (!ops.empty() && precedence(ops.top()) >= precedence(op)) {
        output.push_back(ops.top());
        ops.pop();
      }
      ops.push(op);
      i++;
      continue;
    }

    // ze brackets
    if (c == '(') {
      ops.push("(");
      i++;
      continue;
    }
    if (c == ')') {
      while (!ops.empty() && ops.top() != "(") {
        output.push_back(ops.top());
        ops.pop();
      }
      if (!ops.empty()) ops.pop(); // to remove the dumb "("
      i++;
      continue;
    }

    i++; // skip the ones that i dont know
  }

  while (!ops.empty()) {
    output.push_back(ops.top());
    ops.pop();
  }
  return output;
}

// more DSA that i skipped in uni lol
bool evaluatePostfix(std::vector<String> postfix) {
  std::stack<bool> st;

  for (auto &tok : postfix) {
    if (tok.length() == 1 && isAlpha(tok[0])) {
      st.push(getPinValue(tok[0]));
    } else if (tok == "0" || tok == "1") {
      st.push(tok == "1");
    } else if (tok == "!") {
      if (st.empty()) return false;
      bool a = st.top(); st.pop();
      st.push(!a);
    } else {
      if (st.size() < 2) return false;
      bool b = st.top(); st.pop();
      bool a = st.top(); st.pop();
      st.push(applyOp(tok, a, b));
    }
  }
  return !st.empty() && st.top();
}

// goated evaluate function
bool evaluate(String expr) {
  std::vector<String> postfix = infixToPostfix(expr);
  return evaluatePostfix(postfix);
}

// dont forget this or you just made a website that does nothing
void evaluateLogic(String expr, int outPin) {
  bool result = evaluate(expr);
  digitalWrite(outPin, result ? HIGH : LOW);
}

#endif
