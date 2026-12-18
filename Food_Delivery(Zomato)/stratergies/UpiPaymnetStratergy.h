#ifndef UPI_CARD_PAYMENT_STRATERGY_H
#define UPI_CARD_PAYMENT_STRATERGY_H

#include <iostream>
#include <string>
#include "PaymentStratergy.h"
using namespace std;

class UpiPaymentStratergy : public PaymentStratergy
{
private:
    string mobile;

public:
    UpiPaymentStratergy(const string &mn)
    {
        mobile = mn;
    }

    void pay(double amount) override
    {
        cout << "Paid: " << amount << " using UPI on (" << mobile << ")" << endl;
    }
};

#endif