#include<iostream>
#include<memory>
using namespace std;

class singleton{
    private:
        singleton() = default;
    
    public:
    
        singleton(const singleton& obj) = delete;
        singleton(singleton&& obj) = delete;
        static singleton& getInstance()
        {
            static singleton obj;
            return obj;
            
        }
        void log(const string& str)
        {
            cout<<str<<endl;
        }
        
        // ~singleton(){
        //     delete obj;
        // }
};


int main()
{
    singleton& obj = singleton::getInstance();
    obj.log("hello");
    
    singleton& obj2 = singleton::getInstance();
    
    cout<<"obj 1 address "<<&obj<<endl;
    
    cout<<"obj 2 address "<<&obj2<<endl;
    
    // delete obj2;
    
}