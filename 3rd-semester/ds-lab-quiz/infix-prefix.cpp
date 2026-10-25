#include<iostream>
#include<stack>    // to use stack
#include<string>   // to use string
#include<algorithm>
using namespace std;

//to check precedence of operators (^,*,/,+,-)  
//Note: ()[]{} -> these are paranthesis not operators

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

//function to convert infix to prefix

string infix_prefix(string str){
    stack<char> st;   //declaration of stack
    string prefix = "";  // declaration of resultant string

    //reverse the string
    reverse(str.begin(),str.end());

    //reverse the paranthesis
    for(int i = 0; i < str.length(); i++){
        if(str[i] == '('){
            str[i] = ')';
        }else if(str[i] == ')'){
            str[i] = '(';
        }
    }

    //check every character of string
    for(int i = 0; i < str.length(); i++){
        //if an operand push to stack
        if(isalnum(str[i])){
            prefix += str[i];
        }else if(str[i] == '('){
            //if ( push it to the stack
            st.push(str[i]);
        }else if(str[i] == ')'){
            //if ) remove all character from stack unless the top of stack is (
            while(!st.empty() && st.top() != '('){
                prefix += st.top();
                st.pop();
            }
            //remove ( from stack
            st.pop();
        }else{
            //check precedence of operators
            while (!st.empty() && precedence(st.top()) >= precedence(str[i])){
                prefix += st.top();
                st.pop();
            }
            st.push(str[i]);            
        }
    }
    //remove the rest operators of stack
    while(!st.empty()){
        prefix += st.top();
        st.pop();
    }

    //reverse the notation resultant from upper loop
    reverse(prefix.begin(),prefix.end());
    return prefix;
}


int main(){
    string str = "(a+b-c)*(d/e+f)";
    cout<<infix_prefix(str);

}