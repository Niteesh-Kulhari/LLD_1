#ifndef SCHEDULED_ORDER_FACTORY_H
#define SCHEDULED_ORDER_FACTORY_H

#include "OrderFactory.h"
#include "../models/DeliveryOrder.h"
#include "../models/PickupOrder.h"
#include "../utils/TimeUtils.h"
using namespace std;

class ScheduledOrderFactory : public OrderFactory
{
private:
    string scheduleTime;

public:
    ScheduledOrderFactory(string scheduledTime)
    {
        this->scheduleTime = scheduledTime;
    }

    Order *createOrder(User *user, Cart *cart, Restaurant *restaurant, const vector<MenuItem> &items, PaymentStratergy *paymentStratergy, double totalCost, const string &orderType) override
    {
        Order *order = nullptr;

        if (orderType == "Delivery")
        {
            auto deliveryOrder = new DeliveryOrder();
            deliveryOrder->setUserAddress(user->getAddress());
            order = deliveryOrder;
        }
        else
        {
            auto pickupOrder = new PickupOrder();
            pickupOrder->setRestaurantAddress(restaurant->getLocation());
            order = pickupOrder;
        }

        order->setUser(user);
        order->setRestaurrant(restaurant);
        order->setItem(items);
        order->setPaymentStratergy(paymentStratergy);
        order->setScheduled(scheduleTime);
        order->setTotal(totalCost);
        return order;
    }
};

#endif