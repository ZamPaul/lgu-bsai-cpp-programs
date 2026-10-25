#include <iostream>
#include <string>
#include <stack>
#include <algorithm>
#include <cctype>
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

// Function to reverse a string
string reverseString(string str)
{
    reverse(str.begin(), str.end());
    return str;
}

// Function to convert infix expression to prefix
string infixToPrefix(string str)
{
    // Step 1: Reverse the infix expression
    reverse(str.begin(), str.end());

    // Step 2: Swap '(' with ')' and ')' with '('
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '(')
            str[i] = ')';
        else if (str[i] == ')')
            str[i] = '(';
    }

    stack<char> st;
    string postfix;

    // Step 3: Convert the reversed expression to postfix
    for (char c : str)
    {
        // If operand
        if (isalnum(c))
        {
            postfix += c;
        }

        // If opening parenthesis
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

            if (!st.empty())
                st.pop();
        }

        // If operator
        else
        {
            while (!st.empty() &&
                   precedence(st.top()) > precedence(c))
            {
                postfix += st.top();
                st.pop();
            }

            st.push(c);
        }
    }

    // Step 4: Pop remaining operators
    while (!st.empty())
    {
        postfix += st.top();
        st.pop();
    }

    // Step 5: Reverse postfix to get prefix
    reverse(postfix.begin(), postfix.end());

    return postfix;
}

int main()
{
    string str;

    cout << "Enter infix expression: ";
    cin >> str;

    cout << "Prefix expression: "
         << infixToPrefix(str) << endl;

    return 0;
}