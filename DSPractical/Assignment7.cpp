#include <iostream>
#include <stack>
#include <string>
using namespace std;

int checkParenthesized(const string &expr) {
    stack<char> s;
    bool hasParentheses = false;  // Flag to check if any parentheses exist
    
    for (char ch : expr) {
        // Allow letters, digits, operators, spaces, and brackets
        if (isalnum(ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
            ch == '^' || ch == ' ' || ch == '(' || ch == ')' || ch == '{' || ch == '}' ||
            ch == '[' || ch == ']')
        {
            if (ch == '(' || ch == '{' || ch == '[') {
                s.push(ch);
                hasParentheses = true;  // We found an opening parenthesis
            }
            else if (ch == ')' || ch == '}' || ch == ']') {
                if (s.empty()) return 2; // No opening bracket for closing one

                char top = s.top();
                s.pop();
                if ((ch == ')' && top != '(') ||
                    (ch == '}' && top != '{') ||
                    (ch == ']' && top != '[')) {
                    return 2; // Mismatch between brackets
                }
            }
        }
        else {
            return 3; // Invalid character found in the expression
        }
    }

    if (!hasParentheses) return 4; // No parentheses were found in the expression

    if (!s.empty()) return 2; // Some brackets were not closed
    return 1; // Expression is well parenthesized
}

int main() {
    string expr;
    cout << "Enter an expression: ";
    getline(cin, expr); 
    int result = checkParenthesized(expr);
    if (result == 1)
        cout << "Expression is WELL parenthesized." << endl;
    else if (result == 2)
        cout << "Expression is NOT parenthesized properly." << endl;
    else if (result == 3)
        cout << "INVALID input found in expression." << endl;
    else if (result == 4)
        cout << "No parentheses found in the expression." << endl;

    return 0;
}
