#include <iostream>
#include "../include/money.h"

using namespace std;


int main(int argc, char** argv){
    Money mon1 = Money("1");
    Money mon2 = Money("0");
    cout << mon1.add(mon2);
}