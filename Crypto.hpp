#pragma once
#include <iostream>
#include "Payment.hpp"

using namespace std;

class Crypto : public Payment{
private:
    string walet;
public:
    Crypto(string o,strig wal): walet(wal),Payment(o){}
    double commision(double ammount) override{return ammount * 0.01 + 5;}
    string name() override{return "crypt";}
};

