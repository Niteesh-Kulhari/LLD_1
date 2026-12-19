#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class ISubscriber
{
public:
    virtual void update() = 0;
    virtual ~ISubscriber() {}
};

class IChannel
{
public:
    virtual void subscribe(ISubscriber *subscriber) = 0;
    virtual void unSubscribe(ISubscriber *subscriber) = 0;
    virtual void notifySubscribers() = 0;
    virtual ~IChannel() {}
};

// Concrete Subject: A Youtube channel that observers can subscribe to

class Channel : public IChannel
{
private:
    vector<ISubscriber *> subscribersList;
    string name;
    string latestVideo;

public:
    Channel(const string &name) : name(name) {}

    void subscribe(ISubscriber *subscriber) override
    {
        if (find(subscribersList.begin(), subscribersList.end(), subscriber) == subscribersList.end())
        {
            subscribersList.push_back(subscriber);
        }
    }

    void unSubscribe(ISubscriber *subscriber) override
    {
        auto it = find(subscribersList.begin(), subscribersList.end(), subscriber);
        if (it != subscribersList.end())
        {
            subscribersList.erase(it);
        }
    }

    void notifySubscribers() override
    {
        for (ISubscriber *sub : subscribersList)
        {
            sub->update();
        }
    }

    void uploadVideo(const string &title)
    {
        latestVideo = title;
        cout << "\n[" << name << " uploaded \"" << title << "\"]\n";
        notifySubscribers();
    }

    string getVideoData()
    {
        return "\nCheckout our new video : " + latestVideo + "\n";
    }
};

class Subscriber : public ISubscriber
{
private:
    string name;
    Channel *channel;

public:
    Subscriber(const string &name, Channel *channel) : name(name), channel(channel) {}
    void update() override
    {
        cout << "Hey " << name << "," << channel->getVideoData() << endl;
    }
};

int main()
{
    Channel *channel = new Channel("NickGaming");
    Subscriber *sub1 = new Subscriber("Niteesh", channel);
    Subscriber *sub2 = new Subscriber("hack", channel);

    channel->subscribe(sub1);
    channel->subscribe(sub2);

    channel->uploadVideo("Gta 5 robbing a bank");

    channel->unSubscribe(sub2);

    channel->uploadVideo("Robbing a house in GTA 6");
    return 0;
}