#include <iostream>
#include <mutex>

using namespace std;

class Singleton
{
private:
    static Singleton *instance;
    static mutex mtx;

    Singleton()
    {
        cout << "Singleton Constructor. New Object created" << endl;
    }

public:
    static Singleton *getInstance()
    {
        // ------------------- Creating Singleton object using locking for thread safety---------------------------
        // if (instance == nullptr)
        // {
        //     lock_guard<mutex> lock(mtx);
        //     if (instance == nullptr)
        //     {
        //         instance = new Singleton();
        //     }
        // }

        // return instance;

        // --------------------- Eager Initialization -------------------------
        return instance;
    }
};

Singleton *Singleton::instance = new Singleton();
mutex Singleton::mtx;

int main()
{
    Singleton *s1 = Singleton::getInstance();
    Singleton *s2 = Singleton::getInstance();

    cout << (s1 == s2) << endl;
}