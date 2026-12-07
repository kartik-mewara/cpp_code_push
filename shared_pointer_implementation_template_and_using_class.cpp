#include<iostream>
using namespace std;


template <typename T>
class myshared{
    private:
        int* count;
        T* ptr;
    public:
        myshared(T* pt = nullptr):ptr(pt),count(new int(1)){}
        
        myshared(const myshared& obj){
            
            ptr = obj.ptr;
            count = obj.count;
            (*count)++;
        }
        
        myshared& operator=(const myshared& obj)
        {
            if(this!=&obj){
                (*count)--;
                if(*count ==0){
                    delete count;
                    delete ptr;
                }
                
                ptr = obj.ptr;
                count = obj.count;
                (*count)++;
            }
            
            
            
            return *this;
        }
        
        ~myshared(){
            
            (*count)--;
            
            if(*count ==0){
                delete count;
                delete ptr;
            }
        }
        
        T& operator*() const { return *ptr ;}
        T* operator->() const { return ptr; }
        T* get() const { return ptr; }
        
        int* int_cout() const { return count; }
    
};


class base{
    public:
        virtual void print() = 0;
    
};


class derived: public base{
    public:
        void print() override{
            cout<<"printing from derived"<<endl;
        }
};

int main()
{
    myshared<int> obj1(new int(10));
    
    cout<<*obj1.int_cout()<<endl;
    
    
    myshared<int> obj2 = obj1;
    
    cout<<*obj1.int_cout()<<endl;
    
    myshared<base> obj = new derived();
    
    obj->print();
    
    
}