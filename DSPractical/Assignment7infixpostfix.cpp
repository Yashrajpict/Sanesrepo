#include <iostream>
#include <string>
#include <cmath>
using namespace std;

#define MAX 100

class Stack {
private:
    char arr[MAX];
    int top;

public:
    Stack() : top(-1) {}

    bool isEmpty() {
        return top == -1;
    }

    void push(char ch) {
        if (top < MAX - 1) {
            arr[++top] = ch;
        }
    }

    char pop() {
        if (!isEmpty()) {
            return arr[top--];
        }
        return '\0';
    }

    char peek() {
        if (!isEmpty()) {
            return arr[top];
        }
        return '\0';
    }
};

class EvalStack {
private:
    int arr[MAX];
    int top;

public:
    EvalStack() : top(-1) {}

    bool isEmpty() {
        return top == -1;
    }

    void push(int val) {
        if (top < MAX - 1) {
            arr[++top] = val;
        }
    }

    int pop() {
        if (!isEmpty()) {
            return arr[top--];
        }
        return 0;
    }
};

int precedence(char op) {
    if (op == '^')
        return 3;
    else if (op == '*' || op == '/')
        return 2;
    else if (op == '+' || op == '-')
        return 1;
    return 0;
}

bool isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
}

bool isOperand(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

string infixToPostfix(string infix) {
    Stack s;
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i];

        if (ch == ' ')
            continue;

        if (isOperand(ch)) {
            postfix += ch;
        }
        else if (ch == '(') {
            s.push(ch);
        }
        else if (ch == ')') {
            while (!s.isEmpty() && s.peek() != '(') {
                postfix += s.pop();
            }
            s.pop();
        }
        else if (isOperator(ch)) {
            while (!s.isEmpty() && precedence(s.peek()) >= precedence(ch)) {
                postfix += s.pop();
            }
            s.push(ch);
        }
    }

    while (!s.isEmpty()) {
        postfix += s.pop();
    }

    return postfix;
}

int evaluatePostfix(string postfix) {
    EvalStack s;

    for (int i = 0; i < postfix.length(); i++) {
        char ch = postfix[i];

        if (ch >= '0' && ch <= '9') {
            s.push(ch - '0');
        }
        else if (isOperator(ch)) {
            int op2 = s.pop();
            int op1 = s.pop();
            int result;

            switch(ch) {
                case '+': result = op1 + op2; break;
                case '-': result = op1 - op2; break;
                case '*': result = op1 * op2; break;
                case '/': result = op1 / op2; break;
                case '^': result = pow(op1, op2); break;
                default: result = 0;
            }

            s.push(result);
        }
    }

    return s.pop();
}

int main() {
    int choice;
    string infix, postfix;

    do {
        cout << "\n--- Infix to Postfix Converter ---\n";
        cout << "1. Convert Infix to Postfix\n";
        cout << "2. Evaluate Postfix Expression\n";
        cout << "3. Convert and Evaluate\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1:
                cout << "Enter infix expression: ";
                getline(cin, infix);
                postfix = infixToPostfix(infix);
                cout << "Postfix: " << postfix << endl;
                break;

            case 2:
                cout << "Enter postfix expression (digits only): ";
                getline(cin, postfix);
                cout << "Result: " << evaluatePostfix(postfix) << endl;
                break;

            case 3:
                cout << "Enter infix expression: ";
                getline(cin, infix);
                postfix = infixToPostfix(infix);
                cout << "Postfix: " << postfix << endl;

                bool hasOnlyDigits = true;
                for (char ch : postfix) {
                    if (!isOperator(ch) && !(ch >= '0' && ch <= '9')) {
                        hasOnlyDigits = false;
                        break;
                    }
                }

                if (hasOnlyDigits) {
                    cout << "Result: " << evaluatePostfix(postfix) << endl;
                } else {
                    cout << "Cannot evaluate: expression contains variables\n";
                }
                break;

            case 4:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 4);

    return 0;
}