#include <iostream>
#include <string>
#include <stack>
using namespace std;

// Function to determine operator precedence
int precedence(char c)
{
    if (c == '^')
        return 3;
    else if (c == '*' || c == '/')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return -1;
}

// Function to convert infix expression to postfix
string infixToPostfix(string str)
{
    stack<char> st;
    string postfix;

    for (char c : str)
    {
        // If operand, add it directly to postfix
        if (isalnum(c))
        {
            postfix += c;
        }

        // If opening parenthesis, push it onto stack
        else if (c == '(')
        {
            st.push(c);
        }

        // If closing parenthesis
        else if (c == ')')
        {
            while (!st.empty() && st.top() != '(')
            {
                postfix += st.top();
                st.pop();
            }

            // Remove '('
            if (!st.empty())
                st.pop();
        }

        // If operator
        else
        {
            while (!st.empty() &&
                   precedence(st.top()) >= precedence(c))
            {
                postfix += st.top();
                st.pop();
            }

            st.push(c);
        }
    }

    // Pop remaining operators
    while (!st.empty())
    {
        postfix += st.top();
        st.pop();
    }

    return postfix;
}

int main()
{
    string str;

    cout << "Enter infix expression: ";
    cin >> str;

    cout << "Postfix expression: "
         << infixToPostfix(str) << endl;

    return 0;
}