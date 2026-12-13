#include<iostream>
#include<algorithm>
#include<stack>
#include<queue>

using namespace std;

int main(){
    // <Node>queue q;
    stack<int> s;
    queue<int> q;

    q.push(10);
    s.push(20);

    cout << q.front() << endl;
    cout << s.top();

    return 0;
}