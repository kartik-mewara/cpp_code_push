#include<iostream>
using namespace std;

class Toy{
    public:
    virtual void type() = 0;
    virtual void wheel() = 0;
    virtual void name() = 0;
    virtual ~Toy() = default;
};


class car: public Toy{
    public:
    
    void type() override
    {
        cout<<"CAR"<<endl;
    }
    
    void wheel() override{cout<<"4"<<endl;}
    void name() override{cout<<"Porsche"<<endl;}
        
};


class plane: public Toy{
    public:
        void type() override{cout<<"Airplane"<<endl;}
        void wheel() override{cout<<"2"<<endl;}
        void name() override{cout<<"Airbus"<<endl;}
};


class boat: public Toy{
    public:
        void type() override{cout<<"Boat"<<endl;}
        void wheel() override{cout<<"0"<<endl;}
        void name() override{cout<<"yachet"<<endl;}
};

class factory{
    public:
        static Toy* createObj(int a){
        // static Toy* obj;
        // while(a){
        switch(a){
            case 1:
            {
                return new car;
                // break;
            }
            case 2:
            {
                return new plane;
                // break;
            }
            case 3:
            {
                return new boat;
                // break;
            }
            default:
            {
                cout<<"No case caled";
                return nullptr;
                // break;
            }
            
        }
        // return obj;
        // }
        }    
};
int main()
{
    int a;
    // cout<<"enter type for tou from 1 to 3"<<endl;
    // cin>>a;
    while(cout<<"enter type for tou from 1 to 3" && cin>>a && a!=0)
        {
        Toy* obj = factory::createObj(a);
        obj->type();
        obj->wheel();
        obj->name();    
        // cout<<"enter type for tou from 1 to 3"<<endl;
        // cin>>a;
        delete obj;
        }
    
}