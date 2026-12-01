#include <iostream>
#include <memory>
using namespace std;

// 1. Products: what gets made
struct Coffee { virtual void show() = 0; virtual ~Coffee() = default; };
struct Cup    { virtual void show() = 0; virtual ~Cup() = default; };

struct Espresso : Coffee { void show() override { cout << "Espresso\n"; } };
struct Filter   : Coffee { void show() override { cout << "Filter coffee\n"; } };
struct Ceramic  : Cup    { void show() override { cout << "Ceramic cup\n"; } };
struct Paper    : Cup    { void show() override { cout << "Paper cup\n"; } };

// 2. Abstract factory: the list of things a café can make
struct Cafe {
    virtual unique_ptr<Coffee> makeCoffee() = 0;
    virtual unique_ptr<Cup>    makeCup() = 0;
    virtual ~Cafe() = default;
};

// 3. Concrete factories: one per family
struct Premium : Cafe {
    unique_ptr<Coffee> makeCoffee() override { return make_unique<Espresso>(); }
    unique_ptr<Cup>    makeCup()    override { return make_unique<Ceramic>(); }
};
struct Takeaway : Cafe {
    unique_ptr<Coffee> makeCoffee() override { return make_unique<Filter>(); }
    unique_ptr<Cup>    makeCup()    override { return make_unique<Paper>(); }
};

// 4. Client
int main() {
    unique_ptr<Cafe> cafe = make_unique<Premium>();   // choose the family ONCE

    cafe->makeCoffee()->show();   // Espresso
    cafe->makeCup()->show();      // Ceramic cup
}