#include<iostream>
#include<memory>
using namespace std;

class coffee{
    public:
        virtual void make() = 0;
        virtual ~coffee() = default;
};

class cappuccino: public coffee
{
    public:
        void make() override{
            cout<<"Cappuccino"<<endl;
        }
};


class moca: public coffee
{
    public:
        void make() override{
            cout<<"moca"<<endl;
        }
};


class latte: public coffee
{
    public:
        void make() override{
            cout<<"latte"<<endl;
        }
};

class machine{
    public:
        static unique_ptr<coffee> drink(int a){
            switch(a){
                case 1:
                {
                    return unique_ptr<coffee>(new cappuccino());
                }
                case 2:
                {
                    return unique_ptr<coffee>(new moca());
                }
                case 3:
                {
                    return unique_ptr<coffee>(new latte());
                }
                default:
                {
                    return nullptr;
                }
            }
        }
};

int main()
{
        int a;
        while(cout<<"Enter what you want to drink from 1 to 3 = " && cin>>a && a!=0){
            
            // cin>>a;
            unique_ptr<coffee> obj = machine::drink(a);
            
            obj->make();
            
            // delete obj;
        }
       
}