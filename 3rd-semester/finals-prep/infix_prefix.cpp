#include<iostream>
#include<stack>
#include<string>
#include<algorithm>

using namespace std;

int precedence(char c){
    if(c == '^'){
        return 3;
    }else if(c == '*' || c == '/'){
        return 2;
    }else if(c == '+' || c == '-'){
        return 1;
    }else{
        return 0;
    }
}

string infix_prefix(string str){
    stack<char> st;
    string prefix = "";

    reverse(str.begin(), str.end());

    for(int i=0; i<str.length(); i++){
        if(str[i] == "("){
            str[i] = ")";
        }else if(str[i] == ")"){
            str[i] = "(";
        }
    }

    for(int i=0; i<str.length(); i++){
        // check if is an integer
        if(isalnum(str[i])){
            prefix += str[i];
        // check if it is an opening bracket
        }else if(str[i] == '('){
            st.push(str[i]);
        // check if it is a closing bracket
        }else if(str[i] == ')'){
            while(!st.empty() && st.top() != '('){
                prefix += st.top();
                st.pop();
            }

            // removing "(" from the stack
            st.pop();
        }else{
            while(!st.empty() && precedence(st.top()) >> precedence(str[i])){
                prefix += st.top();
                st.pop();
            }

            st.push(str[i]);
        }
        // all operators
    }


    // out of the loop
    // pop remaining operators
    while(!st.empty()){
        prefix += st.top();
        st.pop();
    }

    reverse(prefix.begin(), prefix.end());
    
    // return
    return prefix;
}

int main(){
    string str = "(a+b+c)*(e/d+f)";
    cout << infix_prefix(str);

    return 0;
}