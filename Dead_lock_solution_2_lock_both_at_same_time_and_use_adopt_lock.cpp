#include<iostream>
#include<mutex>
#include<thread>
#include<chrono>

using namespace std;

mutex mtx1,mtx2;

void t1()
{
    lock(mtx1,mtx2);
    lock_guard<mutex> x(mtx1,adopt_lock);
    this_thread::sleep_for(chrono::milliseconds(10));
    lock_guard<mutex> y(mtx2,adopt_lock);
}

void t2()
{
    lock(mtx1,mtx2);
    lock_guard<mutex> y(mtx2,adopt_lock);
    this_thread::sleep_for(chrono::milliseconds(10));
    lock_guard<mutex> x(mtx1,adopt_lock);
}


int main()
{
    thread a(t1);
    thread b(t2);
    
    a.join();
    b.join();
    
    
    cout<<"Done"<<endl;
}