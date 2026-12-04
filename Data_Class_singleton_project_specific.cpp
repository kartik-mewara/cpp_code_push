#include<iostream>
#include<array>
#include<string>
#include<mutex>
using namespace std;

class ADIData{
    private :
        mutex mtx;
        std::array<std::string,5> readStructureStatus;
        ADIData(){
            readStructureStatus.fill("OK");
        }
    
    public:
    static ADIData& getInstance(){
        static ADIData obj;
        return obj;
    }
    
    enum structureStatusCheck{
        TCanRX_FR_3MAA0,
        TCanRX_FL_3MAA0,
        TCanRX_RR_3MAA0,
        TCanRX_RL_3MAA0,
    };
    
    
    string getStatus(int index){
        if(index>=0 && index <= 10){
            return readStructureStatus[index];
        }
    }
    
    void setStructStatus(int index,const string& status)
    {
        lock_guard<mutex> lock(mtx);
        if(index>=0 && index <= 10){
            readStructureStatus[index] = status;
        }
        
    }
    
    
};

int main()
{
    ADIData& obj = ADIData::getInstance();
    obj.setStructStatus(obj.structureStatusCheck::TCanRX_FR_3MAA0,"NOT_OK");
    cout<<obj.getStatus(obj.structureStatusCheck::TCanRX_FR_3MAA0)<<endl;
}