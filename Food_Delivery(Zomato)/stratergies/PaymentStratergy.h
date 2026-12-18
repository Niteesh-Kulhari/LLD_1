#ifndef PAYMENT_STRATERGY_H
#define PAYMENT_STRATERGY_H

#include <iostream>
#include <string>
using namespace std;

class PaymentStratergy
{
public:
    virtual void pay(double amount) = 0;

    virtual ~PaymentStratergy() {}
};

#endif