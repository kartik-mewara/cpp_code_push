#include<iostream>
using namespace std;
class AdaptiveApplication{
    protected:
        virtual void onInitialize() = 0;
        virtual void run() = 0;
        virtual void onTerminate() = 0;
        
    public:
        void Execute(){
            onInitialize();
            run();
            onTerminate();
        }
        virtual ~AdaptiveApplication() = default;
    
};

class VehicleInfo final :public AdaptiveApplication{
    public:
        ~VehicleInfo(){
            cout<<"destructor for vehicle info"<<endl;
        }
    protected:
        void onInitialize() override{
            cout<<"onInitialize"<<endl;
        }
        
        void run() override{
            cout<<"run"<<endl;
        }
        
        void onTerminate() override{
            cout<<"onTerminate"<<endl;
        }
};

int main()
{
    AdaptiveApplication* obj = new VehicleInfo;
    obj->Execute();
    delete obj;
}