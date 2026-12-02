#include<iostream>
#include<thread>
// #include<mutex>
#include<atomic>
using namespace std;

// int counter = 0;

atomic<int> counter{0};
// mutex mtx;
void increment()
{
    for(int i=0;i<50000;i++){
    // lock_guard<mutex> lock(mtx);
    counter++;
    }
}

int main()
{
    thread t1(increment);
    thread t2(increment);
    
    // cout<<counter<<endl;
    
    t1.join();
    t2.join();
    
    cout<<counter<<endl;
}