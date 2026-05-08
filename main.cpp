#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cctype>
#include <sstream>
#include <stack>
#include "include/ArrayStack.h"
using namespace std;

// Token

struct Token {
    string value;   // number, operator, or parenthesis
};

// Tokenizer

vector<Token> tokenize(const string& line) {
    vector<Token> tokens;
    // TODO
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(Token{token});
    }

    for (Token h : tokens ) {
        cout <<  h.value << endl;
    }

    return tokens;

}

// Helpers

bool isOperator(const string& s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int precedence(const string& op) {
    // TODO
    if (op == "+" || op == "-") {
        return 1;
    }
    if (op == "*" || op == "/") {
        return 2;
    }
    return 0;
}

// Detection

bool isValidPostfix(const vector<Token>& tokens) {
    // TODO
    if (tokens.empty()) {
        return false;
    }
    if (isOperator(tokens[0].value)) {
        return false;
    }
    if (isOperator(tokens[tokens.size()-1].value)) {
        return true;
    }
    return false;

}

bool isValidInfix(const vector<Token>& tokens) {
    // TODO
    if (tokens.empty()) {
        return false;
    }
    if (isOperator(tokens[0].value) || isOperator(tokens[tokens.size()-1].value)) {
        return false;
    }
    for (int i = 0; i < tokens.size()-1; ++i) {
        if (isOperator(tokens[i].value) && isOperator(tokens[i+1].value)) {
            return false;
        }
    }
    return true;

}

// Conversion

vector<Token> infixToPostfix(const vector<Token>& tokens) {
    vector<Token> output;
    // TODO
    if (tokens.empty()) {
        return output;
    }
    stack<Token> stack;
    for (int i = 0; i < tokens.size(); ++i) {
        if (!isOperator(tokens[i].value) && !tokens.empty()) {
            output.push_back(tokens[i]);
        }
        if (isOperator(tokens[i].value)) {
            if (stack.empty()) {
                stack.push(tokens[i]);
            }
            else  {
                if (precedence(stack.top().value) > precedence(tokens[i].value)) {
                    Token h = {stack.top().value};
                    stack.pop();
                    output.push_back(h);
                }
                if (precedence(stack.top().value) == precedence(tokens[i].value)) {
                    Token g = {stack.top().value};
                    stack.pop();
                    output.push_back(g);
                }
                stack.push(tokens[i]);
                }
            }
        }
    while (!stack.empty()) {
        output.push_back(stack.top());
        stack.pop();
    }
    return output;
    }

// Evaluation

double evalPostfix(const vector<Token>& tokens) {
    ArrayStack<double> stack;
    // TODO
    for (Token b : tokens ) {
        if (!isOperator(b.value)) {
            double v;
            istringstream stream(b.value);

            if (stream >> v) {
                stack.push(v);
            }
        }
        else {
            double v1 = stack.top();
            stack.pop();
            double v2 = stack.top();
            stack.pop();
            if (b.value == "+") {
                stack.push(v2 + v1);
            }
            if (b.value == "-") {
                stack.push(v2 - v1);
            }
            if (b.value == "*") {
                stack.push(v2 * v1);
            }
            if (b.value == "/") {
                stack.push(v2 / v1);
            }
        }
    }
    return stack.top();
    return 0.0;
}


// Main

int main() {

    string line;
    cout << "Input Equation: " << endl;
    getline(cin, line);
    cout << "line is:" << line << endl;
    vector<Token> tokens = tokenize(line);

    if (isValidPostfix(tokens)) {
        cout << "FORMAT: POSTFIX\n";
        cout << "RESULT: " << evalPostfix(tokens) << "\n";
    }
    else if (isValidInfix(tokens)) {
        vector<Token> postfix = infixToPostfix(tokens);
        cout << "FORMAT: INFIX\n";
        cout << "POSTFIX: ";
        for (const auto& t : postfix) {
            cout << t.value << " ";
        }
        cout << "\n";
        cout << "RESULT: " << evalPostfix(postfix) << "\n";
    }
    else {
        cout << "FORMAT: NEITHER\n";
        cout << "ERROR: invalid expression\n";
    }

    return 0;
}
