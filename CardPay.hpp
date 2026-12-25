#pragma once
#include <iostream>
#include "Payment.hpp"

using namespace std;

class CardPayment : public Payment{
protected:
    string number;
public:
    CardPayment(string own,string num): number(num) , Payment(own){}
    double commision(double ammount) override{return ammount * 0.02;}
    string name() override{return "card";}
};
