#ifndef ZOMATO_H
#define ZOMATO_H

#include <vector>
#include <string>
#include "models/User.h"
#include "models/Restaurant.h"
#include "models/Cart.h"
#include "managers/OrderManager.h"
#include "managers/RestaurantManager.h"
#include "stratergies/PaymentStratergy.h"
#include "stratergies/CreditCardPaymentStratergy.h"
#include "stratergies/UpiPaymnetStratergy.h"
#include "Factories/NowOrderFactory.h"
#include "Factories/ScheduledOrderFactory.h"
#include "Services/NotificationService.h"
#include "utils/TimeUtils.h"

class ZomatoApp
{
public:
    ZomatoApp()
    {
        // To initialize dummy restaurants for oup app
        initializeRestaurant();
    }

    void initializeRestaurant()
    {
        Restaurant *restaurant1 = new Restaurant("Chipotle", "NJ");
        restaurant1->addMenuItem(MenuItem("p1", "Burrito Bowl", 12));
        restaurant1->addMenuItem(MenuItem("p2", "Tacos", 9));
        restaurant1->addMenuItem(MenuItem("p3", "Coke", 2));

        Restaurant *restaurant2 = new Restaurant("Dominos", "NY");
        restaurant2->addMenuItem(MenuItem("p4", "Margherita Pizza", 14));
        restaurant2->addMenuItem(MenuItem("p5", "Farmhouse Pizza", 17));
        restaurant2->addMenuItem(MenuItem("p6", "Garlic Bread", 6));

        Restaurant *restaurant3 = new Restaurant("Burger King", "NJ");
        restaurant3->addMenuItem(MenuItem("p7", "Whopper", 8));
        restaurant3->addMenuItem(MenuItem("p8", "Veggie Burger", 7));
        restaurant3->addMenuItem(MenuItem("p9", "French Fries", 3));

        Restaurant *restaurant4 = new Restaurant("Panda Express", "NY");
        restaurant4->addMenuItem(MenuItem("p10", "Orange Chicken", 11));
        restaurant4->addMenuItem(MenuItem("p11", "Fried Rice", 5));
        restaurant4->addMenuItem(MenuItem("p12", "Spring Rolls", 4));

        RestaurantManager *restaurantManager = RestaurantManager::getInstance();
        restaurantManager->addRestaurant(restaurant1);
        restaurantManager->addRestaurant(restaurant2);
        restaurantManager->addRestaurant(restaurant3);
        restaurantManager->addRestaurant(restaurant4);
    }

    vector<Restaurant *> searchRestaurnats(const string &location)
    {
        return RestaurantManager::getInstance()->searchByLocation(location);
    }

    void selectRestaurant(User *user, Restaurant *restaurant)
    {
        Cart *cart = user->getCart();
        cart->setRestaurant(restaurant);
    }

    void addToCart(User *user, const string &itemcode)
    {
        Restaurant *res = user->getCart()->getRestaurant();
        if (!res)
        {
            cout << "Please select a restaurant before adding items to cart" << endl;
            return;
        }
        for (const auto &item : res->getMenu())
        {
            if (item.getCode() == itemcode)
            {
                user->getCart()->addItem(item);
                break;
            }
        }
    }

    Order *checkoutNow(User *user, const string &orderType, PaymentStratergy *paymentStratergy)
    {
        return checkout(user, orderType, paymentStratergy, new NowOrderFactory());
    }

    Order *checkoutScheduled(User *user, const string &orderType, PaymentStratergy *paymentStratergy, const string &scheduledTime)
    {
        return checkout(user, orderType, paymentStratergy, new ScheduledOrderFactory(scheduledTime));
    }

    Order *checkout(User *user, const string &orderType, PaymentStratergy *ps, OrderFactory *orderFactory)
    {
        if (user->getCart()->isEmpty())
        {
            return nullptr;
        }

        Cart *userCart = user->getCart();
        Restaurant *orderedRestaurant = userCart->getRestaurant();
        vector<MenuItem> itemsOrdered = userCart->getItems();
        double totalCost = userCart->totalCost();

        Order *order = orderFactory->createOrder(user, userCart, orderedRestaurant, itemsOrdered, ps, totalCost, orderType);
        OrderManager::getInstance()->addOrder(order);
        return order;
    }

    void payForOrder(User *user, Order *order)
    {
        bool isPaymentSuccess = order->processPayment();

        if (isPaymentSuccess)
        {
            NotificationService *notification = new NotificationService();
            notification->notify(order);
            user->getCart()->clear();
        }
    }

    void printUserCart(User *user)
    {
        cout << "Items in cart:" << endl;
        cout << "---------------------------------" << endl;
        for (const auto &item : user->getCart()->getItems())
        {
            cout << item.getCode() << " : " << item.getName() << " : $" << item.getPrice() << endl;
        }
        cout << "---------------------------------" << endl;
        cout << "Grand total: $" << user->getCart()->totalCost() << endl;
    }
};

#endif