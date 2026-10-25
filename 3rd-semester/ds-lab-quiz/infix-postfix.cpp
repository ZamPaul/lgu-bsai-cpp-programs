#include<iostream>
#include<stack>    // to use stack
#include<string>   // to use string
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

//function to convert infix to postfix

string infix_postfix(string str){
    stack<char> st;   //declaration of stack
    string postfix = "";  // declaration of resultant string

    //check every character of string
    for(int i = 0; i < str.length(); i++){
        //if an operand push to stack
        if(isalnum(str[i])){
            postfix += str[i];
        }else if(str[i] == '('){
            //if ( push it to the stack
            st.push(str[i]);
        }else if(str[i] == ')'){
            //if ) remove all character from stack unless the top of stack is (
            while(!st.empty() && st.top() != '('){
                postfix += st.top();
                st.pop();
            }
            //remove ( from stack
            st.pop();
        }else{
            //check precedence of operators
            while (!st.empty() && precedence(st.top()) >= precedence(str[i])){
                postfix += st.top();
                st.pop();
            }
            st.push(str[i]);            
        }
    }
    //remove the rest operators of stack
    while(!st.empty()){
        postfix += st.top();
        st.pop();
    }

    return postfix;
}


int main(){
    string str = "(a+b-c)*(d/e+f)";
    cout<<infix_postfix(str);

}