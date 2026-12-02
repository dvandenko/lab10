#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

class Telement {
protected:
    Telement* left;
    Telement* right;

    Telement(Telement* l, Telement* r) : left(l), right(r) {}

public:
    virtual ~Telement() {
        delete left;
        delete right;
    }

    virtual float rezult() const = 0;
};

class Number : public Telement {
private:
    float f;

public:
    Number(float F) : Telement(nullptr, nullptr), f(F) {}

    float rezult() const override {
        return f;
    }
};

class Plus : public Telement {
public:
    Plus(Telement* l, Telement* r) : Telement(l, r) {}

    float rezult() const override {
        return left->rezult() + right->rezult();
    }
};

class Mult : public Telement {
public:
    Mult(Telement* l, Telement* r) : Telement(l, r) {}

    float rezult() const override {
        return left->rezult() * right->rezult();
    }
};

string removeSpaces(string s) {
    s.erase(remove(s.begin(), s.end(), ' '), s.end());
    return s;
}

Telement* form(string s, float xVal = 0.0f, float yVal = 0.0f) {
    s = removeSpaces(s);

    size_t p = s.find('+');
    if (p != string::npos && p > 0) {
        string s1 = s.substr(0, p);
        string s2 = s.substr(p + 1);
        return new Plus(form(s1, xVal, yVal), form(s2, xVal, yVal));
    }

    p = s.find('*');
    if (p != string::npos && p > 0) {
        string s1 = s.substr(0, p);
        string s2 = s.substr(p + 1);
        return new Mult(form(s1, xVal, yVal), form(s2, xVal, yVal));
    }

    if (s == "x") {
        return new Number(xVal);
    }
    if (s == "y") {
        return new Number(yVal);
    }

    return new Number(stof(s));
}

int main() {
    string exprX, exprY, exprF;
    int dec = 2;

    cout << "=== Math Expression Interpreter ===" << endl;
    cout << "Operations: '+' and '*', variables 'x' and 'y', float numbers (with dot)." << endl << endl;

    cout << "Enter expression for x: ";
    getline(cin, exprX);

    cout << "Enter expression for y (or 0 if unused): ";
    getline(cin, exprY);

    cout << "Enter expression for f(x, y): ";
    getline(cin, exprF);

    cout << "Enter precision (decimal places): ";
    cin >> dec;

    Telement* treeX = form(exprX);
    float valX = treeX->rezult();

    Telement* treeY = form(exprY);
    float valY = treeY->rezult();

    Telement* treeF = form(exprF, valX, valY);
    float valF = treeF->rezult();

    cout << fixed << setprecision(dec);
    cout << "\n--- Results ---" << endl;
    cout << "x = " << valX << endl;
    cout << "y = " << valY << endl;
    cout << "f(x, y) = " << valF << endl;

    delete treeX;
    delete treeY;
    delete treeF;

    cout << "\n--- Exercise 1: Tree for 3 * 4 + 2 ---" << endl;
    Number* a = new Number(3);
    Number* b = new Number(4);
    Number* c = new Number(2);
    Mult* m = new Mult(a, b);
    Plus* p = new Plus(m, c);

    cout << fixed << setprecision(8);
    cout << "a.rezult() = " << a->rezult() << endl;
    cout << "m.rezult() = " << m->rezult() << endl;
    cout << "p.rezult() = " << p->rezult() << endl;

    delete p;

    return 0;
}