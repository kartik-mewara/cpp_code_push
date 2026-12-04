#include<iostream>

using namespace std;

class variant{
    public:
        virtual ~variant() = default;
        virtual void readData() = 0;
        virtual void fillData() = 0;
};


class variant3MAA0:public variant
{
    public:
        void readData() override{
            cout<<"3MAA0_read"<<endl;
        }
        
        void fillData() override{
            cout<<"3MAA0_filldata"<<endl;
        }
};

class variant3NTKB:public variant
{
    public:
        void readData() override{
            cout<<"3NTKB_read"<<endl;
        }
        
        void fillData() override{
            cout<<"3NTKB_filldata"<<endl;
        }
};


class classFactory{
    public:
        static variant* CreateVariant(const string& str)
        {
            
            if(str == "3MAA0"){
                return new variant3MAA0;
            }
            else if(str =="3NTKB")
            {
                return new variant3NTKB;
            }
        }
    
    
};




int main()
{
    
    variant* obj = classFactory::CreateVariant("3NTKB");
    obj->readData();
    obj->fillData();
    
    delete obj;
}