#ifndef CART_H
#define CART_H

#include <iostream>
#include <string>
#include <vector>
#include "../models/MenuItem.h"
#include "../models/Restaurant.h"

using namespace std;

class Cart
{
private:
    Restaurant *restaurant;
    vector<MenuItem> items;

public:
    Cart()
    {
        restaurant = nullptr;
    }

    void addItem(const MenuItem &item)
    {
        if (!restaurant)
        {
            cerr << "Cart: set a restaurant befor adding items" << endl;
        }
        items.push_back(item);
    }

    void clear()
    {
        items.clear();
        restaurant = nullptr;
    }

    bool isEmpty()
    {
        return (!restaurant || items.empty());
    }

    double totalCost() const
    {
        double sum = 0;
        for (const auto &i : items)
        {
            sum += i.getPrice();
        }
        return sum;
    }

    // Gettters and Setters
    void setRestaurant(Restaurant *res)
    {
        restaurant = res;
    }

    Restaurant *getRestaurant() const
    {
        return restaurant;
    }

    const vector<MenuItem> &getItems() const
    {
        return items;
    }
};

#endif