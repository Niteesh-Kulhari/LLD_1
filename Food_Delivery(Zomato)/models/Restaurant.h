#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <iostream>
#include <vector>
#include <string>
#include "MenuItem.h"

using namespace std;

class Restaurant
{

private:
    static int nextRestaurantId;
    int restaurantId;
    string name;
    string location;
    vector<MenuItem> menu;

public:
    Restaurant(const string &name, const string &location)
    {
        this->name = name;
        this->location = location;
        this->restaurantId = ++nextRestaurantId;
    }

    ~Restaurant()
    {
        cout << "Destroying Restaurant: " << name << ", and clearing it's menu" << endl;
        menu.clear();
    }

    string getName() const
    {
        return name;
    }

    void setName(const string &name)
    {
        this->name = name;
    }

    string getLocation() const
    {
        return location;
    }

    void setLocation(const string &loc)
    {
        location = loc;
    }

    void addMenuItem(const MenuItem &menuItem)
    {
        menu.push_back(menuItem);
    }

    const vector<MenuItem> &getMenu() const
    {
        return menu;
    }
};

int Restaurant::nextRestaurantId = 0;

#endif