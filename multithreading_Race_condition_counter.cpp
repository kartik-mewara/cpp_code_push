// Race condition in tread, it occurs due to timing when 2 thread try to access same resource at same time, do to the rsult gets impacted in case of counter++, here each thread is doing 3 steps read counter value into its register then, increment value read in register then , copying back the incremented value in memory so if 2 thread will do all this together then 1 increment could be lost as both will read 10 increment and update as 11 if both one by one would have done then value will have been 12


#include<iostream>
#include<thread>
using namespace std;

int counter=0;

void add()
{
    for(int i=0;i<50000;i++){
        counter++;
    }
    
}
int main()
{
    thread t1(add);
    thread t2(add);
    
    t1.join();
    t2.join();
    cout<<counter<<endl;
    
}