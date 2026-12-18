#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <iostream>
#include "User.h"
#include "Restaurant.h"
#include "MenuItem.h"
#include "../stratergies/PaymentStratergy.h"
#include "../utils/TimeUtils.h"
using namespace std;

class Order
{
protected:
    static int nextOrderId;
    int orderId;
    User *user;
    Restaurant *restaurant;
    vector<MenuItem> items;
    PaymentStratergy *paymentStratergy;
    double total;
    string scheduled;

public:
    Order()
    {
        user = nullptr;
        restaurant = nullptr;
        paymentStratergy = nullptr;
        total = 0.0;
        scheduled = "";
        orderId = ++nextOrderId;
    }

    virtual ~Order()
    {
        delete paymentStratergy;
    }

    bool processPayment()
    {
        if (paymentStratergy)
        {
            paymentStratergy->pay(total);
            return true;
        }
        else
        {
            cout << "Please choose a payment mode first" << endl;
        }
        return false;
    }

    virtual string getType() const = 0;

    // Getters and setters
    int getOrderId() const
    {
        return orderId;
    }

    void setUser(User *u)
    {
        user = u;
    }

    User *getUser() const
    {
        return user;
    }

    void setRestaurrant(Restaurant *r)
    {
        restaurant = r;
    }

    Restaurant *getRestaurant() const
    {
        return restaurant;
    }

    void setItem(const vector<MenuItem> &its)
    {
        items = its;
        total = 0;
        for (auto &i : items)
        {
            total += i.getPrice();
        }
    }

    const vector<MenuItem> &getItems() const
    {
        return items;
    }

    void setPaymentStratergy(PaymentStratergy *p)
    {
        paymentStratergy = p;
    }

    void setScheduled(const string &s)
    {
        scheduled = s;
    }

    string getScheduled() const
    {
        return scheduled;
    }

    double getTotal() const
    {
        return total;
    }

    void setTotal(int total)
    {
        this->total = total;
    }
};

int Order::nextOrderId = 0;

#endif