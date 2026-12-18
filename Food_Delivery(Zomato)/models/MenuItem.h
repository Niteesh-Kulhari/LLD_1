#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>
using namespace std;

class MenuItem
{
private:
    string code;
    string name;
    int price;

public:
    MenuItem(const string &code, const string &name, int price)
    {
        this->price = price;
        this->name = name;
        this->code = code;
    }

    const string &getCode() const
    {
        return code;
    }

    void setCode(const string &c)
    {
        code = c;
    }

    const string &getName() const
    {
        return name;
    }

    void setName(const string &n)
    {
        name = n;
    }

    int getPrice() const
    {
        return price;
    }

    void setPrice(const int &p)
    {
        price = p;
    }
};

#endif