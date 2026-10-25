#include <iostream>
using namespace std;
template <typename T>
class Box
{
    T value;

public:
    void setvalue(T v)
    {
        value = v;
    }
    T getvalue()
    {
        return value;
    }
};
int main()
{
    Box<int> b1;
    b1.setvalue(100);
    Box<string> b2;
    b2.setvalue("Allah");
    cout << b1.getvalue();
    cout << b2.getvalue();
    return 0;
}