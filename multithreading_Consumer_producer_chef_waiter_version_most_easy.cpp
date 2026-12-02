#include<iostream>
#include<mutex>
#include<queue>
// #include<conditional_variable>
#include <condition_variable>
#include<thread>
using namespace std;

queue<int> q1;
mutex m;
condition_variable cv;
bool done = false;


void producer(){
    for(int i=1;i<=5;i++){
        lock_guard<mutex> lock(m);
        q1.push(i);
        cv.notify_one();
        cout<<"chef ne dish rakhi hai counter per"<<i<<endl;
        
    }
    
    {
        lock_guard<mutex> lock(m);
        done = true;
    }
    cv.notify_one();
}


void consumer()
{
    while(true)
    {
        unique_lock<mutex> lock(m);
        cv.wait(lock,[](){ return !q1.empty() || done; });
        if(q1.empty() && done){
            break;
        }
        
        int value = q1.front();
        q1.pop();
        lock.unlock();
        cout<<"waiter got dist "<<value<<endl;
    }
    
}


int main()
{
    thread chef(producer);
    thread waiter(consumer);
    
    
    chef.join();
    waiter.join();
    
    cout<<"restaurant closed"<<endl;
    
    
    
}