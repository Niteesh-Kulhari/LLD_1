#ifndef USER_H
#define USER_H

#include <string>
#include "Cart.h"
using namespace std;

class User
{
private:
    int userId;
    string name;
    string address;
    Cart *cart;

public:
    User(int userId, const string &name, const string &address) : userId(userId),
                                                                  name(name),
                                                                  address(address),
                                                                  cart(new Cart()) {}

    ~User()
    {
        delete cart;
    }

    // Getters and setters
    string getName() const
    {
        return name;
    }

    void setName(const string &n)
    {
        name = n;
    }

    string getAddress() const
    {
        return address;
    }

    void setAddress(const string &add)
    {
        address = add;
    }

    Cart *getCart()
    {
        return cart;
    }
};

#endif