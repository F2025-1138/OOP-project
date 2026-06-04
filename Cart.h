
#ifndef CART_H
#define CART_H

#include "Product.h"

class Cart
{
private:
    Product items[50];
    int count;

public:
    Cart();

    void addToCart(Product);
    void showCart();
    float totalBill();
};

#endif
