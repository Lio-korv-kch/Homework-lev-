#pragma once
#include <iostream>
#include <string>

using namespace std;

class Payment{
protected:
    string owner;
public:
    Payment(string own): owner(own){}
    virtual ~Payment(){}
    virtual string name() = 0;
    virtual double commision(double ammount) = 0;
};


