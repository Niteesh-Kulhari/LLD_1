#include <iostream>
#include "Zomato.h"

using namespace std;

int main()
{

    // Creating the main App
    ZomatoApp *app = new ZomatoApp();

    // creating dummy user for app
    User *user = new User(101, "Niteesh", "NJ");
    cout << "User: " << user->getName() << " is active." << endl;

    // User searches for restaurant by location
    vector<Restaurant *> restaurnatList = app->searchRestaurnats("NJ");

    if (restaurnatList.empty())
    {
        cout << "No restuarnats found!" << endl;
        return 0;
    }

    cout << "Found Restaurant" << endl;
    for (auto restaurant : restaurnatList)
    {
        cout << " - " << restaurant->getName() << endl;
    }

    // Select a restaurant to order from
    app->selectRestaurant(user, restaurnatList[0]);

    cout << "Selected Restaurant: " << restaurnatList[0]->getName() << endl;

    // Add items to cart
    app->addToCart(user, "P1");
    app->addToCart(user, "P2");

    app->printUserCart(user);

    Order *order = app->checkoutNow(user, "Delivery", new UpiPaymentStratergy("9414402851"));

    app->payForOrder(user, order);

    delete app;
    delete user;

    return 0;
}