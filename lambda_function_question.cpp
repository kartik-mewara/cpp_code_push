// L3. Write a lambda isEven that takes an int and returns true if it's even. Then use it with count_if to count the even numbers in vector<int> v = {1, 2, 3, 4, 6};.


#include<iostream>
#include<vector>
using namespace std;

int main()
{
    auto isEven = [](int a){ if(a%2==0){ return true;}else{ return false;}};
    
    
    vector<int> a = {1,2,3,4,6};
    auto countIf = [=](){ int n; for(int i=0;i<a.size();i++){ if(isEven(a[i])){n++;} } return n; };
    
    // cout<<a.size();
    cout<<countIf()<<endl;
    
}
