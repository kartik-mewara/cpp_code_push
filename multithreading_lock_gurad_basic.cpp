#include<iostream>
#include<mutex>
#include<thread>
#include<chrono>
using namespace std;

mutex mtx1,mtx2;

void t1()
{
    lock_guard<mutex> x(mtx1);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    lock_guard<mutex> y(mtx2);
}


void t2()
{
    lock_guard<mutex> y(mtx2);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    lock_guard<mutex> x(mtx1);
}

int main()
{
    thread a(t1);
    thread b(t2);
    
    a.join();
    b.join();
    
    cout<<"done"<<endl;
}