
#include "Product.h"

Product::Product()
{
    id = 0;
    name = "";
    price = 0;
    quantity = 0;
}

Product::Product(int id, string name, float price, int quantity)
{
    this->id = id;
    this->name = name;
    this->price = price;
    this->quantity = quantity;
}

int Product::getId()
{
    return id;
}

string Product::getName()
{
    return name;
}

float Product::getPrice()
{
    return price;
}

int Product::getQuantity()
{
    return quantity;
}

void Product::display()
{
    cout << id << "\t"
         << name << "\t"
         << price << "\t"
         << quantity << endl;
}
