#include <iostream>
using namespace std;

class Box {
private:
    int value;

public:
    void setValue(int v) {
        value = v;
    }

    int getValue() {
        return value;
    }
};

int main() {
    Box *b = new Box;
    b->setValue(200);
    cout << "Box Value: " << b->getValue() << endl;
    delete b;
    return 0;
}
