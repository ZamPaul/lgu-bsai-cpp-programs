#include <iostream>
#include <string>
using namespace std;

class Laamculator{
    public: 
        float num1;
        float num2;
        float sum = 0;

    Laamculator(float n1, float n2){
        num1 = n1;
        num2 = n2;
    }

    float add(){
        sum = num1 + num2;
        return sum;
    };
};


int main(){
    Laamculator obj1(1,2);
    string answer;

    cout << "Sum of the two numbers: " << obj1.add()<<endl;
     cout<<"is student a dog? Enter yes or no: ";
     cin >> answer;

     if(answer == "yes"){
        cout << "correct";
     }else{
        cout << "wrong";
     }
    return 0;
}