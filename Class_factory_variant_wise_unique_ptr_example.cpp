#include<iostream>
#include<string>
#include<memory>
using namespace std;

class variant{
    public:
        virtual void getData() = 0;
        virtual void fillData() = 0;
        virtual ~variant() = default;
};

class variant3MAA0 final: public variant{
    public:
        void getData() override{
         cout<<"get data 3MAA0"<<endl;
        }
        
        void fillData() override{
            cout<<"fill data 3MAA0"<<endl;
        }
};


class variant3NTKB:public variant{
    public:
        void getData() override{
            cout<<"get data 3NTKB"<<endl;
        }
        
        void fillData() override{
            cout<<"fill data 3NTKB"<<endl;
        }
};


class variantFactory{
    public:
        static unique_ptr<variant> getVaraintFunc(const string& str)
        {
            if(str =="3MAA0"){
                // return unique_ptr<variant>(new variant3MAA0()); //use this in c++11
                
                return make_unique<variant3MAA0>();
                
            }
            else if(str =="3NTKB"){
                // return unique_ptr<variant>(new variant3NTKB());
                
                return make_unique<variant3NTKB>();
                
            }
        }
    
    
};

int main()
{
    unique_ptr<variant> obj = variantFactory::getVaraintFunc("3NTKB");
    obj->getData();
    obj->fillData();
    
}