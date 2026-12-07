#include<iostream>

using namespace std;


template <typename T>
class calc{
    T result;
    public:
        int add(T a,T b){
            result = a +b;
            return result;
        }
};

template <typename T>
T add(T a,T b)
{
    return a+b;
}

int main()
{
    cout<<add(10,20)<<endl;
    
    double a = add(10,20);
    
    
    calc<double> obj;
    
    cout<<obj.add(30,40)<<endl;
    
    // cout<<typeid(10).name()<<endl;
}