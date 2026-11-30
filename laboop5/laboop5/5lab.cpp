#include <windows.h>
#include <iostream>
#include <iomanip>
using namespace std;

// Abstract class CURRENCY, you can't make objects of this class
class Currency {
protected:
    double amount;   // here we keep the sum in hryvnias
public:
    Currency(double a = 0) { amount = a; }   // constructor, just saves the sum

    // pure virtual functions (=0), kids must write what they do
    virtual double convert() const = 0;  // converts hryvnia to another currency
    virtual void show() const = 0;       // prints the result on screen

    virtual ~Currency() {}  // virtual destructor so everything gets deleted fine
};

// Class EURO, inherits from CURRENCY
class Euro : public Currency {
private:
    double rate;   // how many hryvnias for 1 euro
public:
    Euro(double a = 0, double r = 45.2) : Currency(a) { rate = r; }

    // here we convert hryvnias to euros
    virtual double convert() const {
        return amount / rate;
    }

    virtual void show() const {
        cout << amount << " UAH = " << convert() << " EUR (rate " << rate << ")" << endl;
    }
};

// Class DOLLAR, also inherits from CURRENCY
class Dollar : public Currency {
private:
    double rate;   // how many hryvnias for 1 dollar
public:
    Dollar(double a = 0, double r = 41.8) : Currency(a) { rate = r; }

    // here we convert hryvnias to dollars
    virtual double convert() const {
        return amount / rate;
    }

    virtual void show() const {
        cout << amount << " UAH = " << convert() << " USD (rate " << rate << ")" << endl;
    }
};

class Zloty : public Currency {
private:
    double rate;   // how many hryvnias for 1 zloty
public:
    Zloty(double a = 0, double r = 12.5) : Currency(a) { rate = r; }

    virtual double convert() const {
        return amount / rate;
    }

    virtual void show() const {
        cout << amount << " UAH = " << convert() << " PLN (rate " << rate << ")" << endl;
    }
};

int main() {

    double amount;
    cout << "Enter the sum in hryvnias: ";
    cin >> amount;

    if (amount < 0) {   // check so nobody enters a minus
        cout << "The sum can't be negative!" << endl;
        return 0;
    }

    cout << fixed << setprecision(2);   // to have 2 digits after the dot

    Euro e(amount, 45.2);     // euro object
    Dollar d(amount, 41.8);   // dollar object
    Zloty z(amount, 12.5);    // zloty object

    // array of pointers to the BASE class, but inside are addresses of the kids
    Currency* arr[3];
    arr[0] = &e;
    arr[1] = &d;
    arr[2] = &z;

    cout << endl;
    for (int i = 0; i < 3; i++) {
        arr[i]->show();   // late binding here: show() of Euro or Dollar gets called
    }

    return 0;
}