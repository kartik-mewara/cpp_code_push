#include<iostream>

using namespace std;

template <typename T>
class myunqptr{
    private:
        T* ptr;
        
    public:
        explicit myunqptr(T* pt = nullptr):ptr(pt){}
        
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
        
        T& operator*() const {
            return *ptr;
        }
        
        T* operator->() const {
            return ptr;
        }
        
        T* get() const {
            return ptr;
        }
        
        ~myunqptr(){
            delete ptr;
        }
        
};




int main()
{
    myunqptr<int> obj1(new int(10));
    cout<<*obj1<<endl;
    
    myunqptr<int> obj2 = move(obj1);
    
    cout<<*obj2<<endl;
    
    
    myunqptr<int> obj3(new int(20));
    
    obj3 = move(obj2);
    
    cout<<*obj3.get()<<endl;
}