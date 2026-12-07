#include<iostream>
#include<vector>
using namespace std;

class Observer{
    public:
        virtual void getData(int value) = 0;
    
};

class provider{
    private:
        vector<Observer*> list;
        
    public:
        void subscribe(Observer* o)
        {
            list.push_back(o);
        }
        
        void publish(int value){
            for(Observer* o: list){
                o->getData(value);
            }
            
        }
    
};

class Student final: public Observer{
    public:
        void getData(int value) override{
            
            cout<<"Data coming from student"<<value<<endl;
        }
};

int main()
{
    provider p1;
    Student obj;
    
    p1.subscribe(&obj);
    p1.publish(20);
}