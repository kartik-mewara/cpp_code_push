#include<iostream>
#include<memory>
#include<mutex>
using namespace std;

class logger{
    private:
        logger() = default;
        mutex mtx;
    public:
        logger(const logger& obj) = delete;
        logger& operator=(const logger& obj) = delete;
        
        static logger& getInstance(){
            static logger obj;
            return obj;
        }
        
        
        void log(const string& str){
            lock_guard<mutex> lock(mtx);
            cout<<str<<endl;
        }
        
};

int main()
{
    logger& obj = logger::getInstance();
    
    obj.log("hello");
}