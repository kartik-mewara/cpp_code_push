#include<iostream>

using namespace std;


int main()
{
    int x = 10;
    auto g = [x](){cout<<"Value of x is "<<x<<endl;};
    g();
    
    
    // The copy is taken when the lambda is created, not when it's called. Later changes to the original don't affect it.
    int y=10;
    auto c = [y](){ return y+10;};
    y =50;
    cout<<c()<<endl;//output ->20
    
    int z =50;
    auto byRef = [&z](){return z = z+1;};
    
    byRef();
    
    
    cout<<z<<endl;
    
    
}