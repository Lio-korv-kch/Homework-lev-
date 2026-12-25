#pragma once
#include <iostram>
#include 'Payment.hpp'

using namespace std;

class CardPayment : publc Payment{
protected:
    string number;
public:
    CardPayment(string own,string num): number(num) , Payment(own){}
    double commision(double ammount) override{return ammount * 0.02;}
    string name() override{return "card"}
};
