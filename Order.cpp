
#include <iostream>
#include <vector>
#include <string>
#include "CardPay.hpp"
#include "Crypto.hpp"
#include "Cash.hpp"
#include "Payment.hpp"

using namespace std;

struct Item{
    double price;
    string product;
    Item(double p,string pr): price(p), product(pr){}
};

class Order{
private:
    vector<Item*> stock;
    Payment* payment;
    string buyer;
public:
    Order(string b): Payment(nullptr),buyer(b){}
    void addItem(double p,string pr){Item* i = new Item(p,pr);stock.push_back(i);return;}
    void add_Item(double p,string pr){stock.push_back(p,pr);return;}

    void selectPayment(Payment* j){
        payment = j;
        return;
    }

    double subtotal(){
        double subt = 0.00;
        for(Item* t : stock){
            subt += t->price;
        }
        return subt;
    }

    double total(){
        if(payment == nullptr){cout << "exeption";return 0;}
        double s = subtotal();
        return s + payment.commision(s);
    }

    string receipt(){
        if(payment == nullptr){cout << "exeption";return 0;}
        return "Покупатель: " + buyer + ", метод оплаты: " + payment.name() + " стоимость покупки: " + to_string(subtotal()) + " итоговая стоимость покупки: " + to_string(total());
    }

};
