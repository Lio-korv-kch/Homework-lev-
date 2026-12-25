#pragma once
#include <iostram>
#include 'Payment.hpp'

using namespace std;

class CashPayment : public Payment{
public:
    CashPayment(string o): Payment(o){}
    double commision(double ammount) override{return ammount * 0;}
    string name() override{return "cash";}
};

