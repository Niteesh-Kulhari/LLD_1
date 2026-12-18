#ifndef CREDIT_CARD_PAYMENT_STRATERGY_H
#define CREDIT_CARD_PAYMENT_STRATERGY_H

#include <iostream>
#include <string>
#include "PaymentStratergy.h"
using namespace std;

class CreditCardPaymentStratergy : public PaymentStratergy
{
private:
    string cardNumber;

public:
    CreditCardPaymentStratergy(const string &cn)
    {
        cardNumber = cn;
    }

    void pay(double amount) override
    {
        cout << "Paid: " << amount << " using credit card (" << cardNumber << ")" << endl;
    }
};

#endif