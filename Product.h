
#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
using namespace std;

class Product
{
private:
    int id;
    string name;
    float price;
    int quantity;

public:
    Product();
    Product(int, string, float, int);

    int getId();
    string getName();
    float getPrice();
    int getQuantity();

    void display();
};

#endif
