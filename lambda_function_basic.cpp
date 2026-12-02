#include<iostream>

using namespace std;


int add(int a,int b)
{
    cout<<"called from normal"<<endl;
    return a+b;
}


void dispay()
{
    cout<<"Hello jee"<<endl;
}

int main()
{
    auto add = [](int a,int b){ cout<< "called from here"; return a+b;};
    
    auto dispay = [](){cout<<" called from here in lambda";};
    
    cout<<add(1,2);
    
    dispay();
    
    
}