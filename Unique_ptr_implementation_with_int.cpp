#include<iostream>

using namespace std;

class myunqptr{
    private:
        int* ptr;
        
    public:
        myunqptr(int* pt = nullptr):ptr(pt){}
        
        myunqptr(const myunqptr& obj) = delete;
        myunqptr& operator=(const myunqptr& obj) = delete;
        
        myunqptr(myunqptr&& obj) noexcept
        {
            ptr = obj.ptr;
            obj.ptr = nullptr;
        }
        
        myunqptr& operator=(myunqptr&& obj) noexcept{
            if(this!=&obj)
            {
                delete ptr;
                ptr = obj.ptr;
                obj.ptr = nullptr;
            }
            
            return *this;
        }
        
        int& operator*(){
            return *ptr;
        }
        
        int* operator->(){
            return ptr;
        }
        
        int* get(){
            return ptr;
        }
        
        ~myunqptr(){
            delete ptr;
        }
        
};




int main()
{
    myunqptr obj1(new int(10));
    cout<<*obj1<<endl;
    
    myunqptr obj2 = move(obj1);
    
    cout<<*obj2<<endl;
    
    
    myunqptr obj3(new int(20));
    
    obj3 = move(obj2);
    
    cout<<*obj3.get()<<endl;
}