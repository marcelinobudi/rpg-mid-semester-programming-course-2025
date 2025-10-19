#include <iostream>
using namespace std;

struct play{
    int b;
    int a;
    int c;
};

play hei = {.a = 0,  .c=8};

int main() {
    cout << hei.c << endl;
}