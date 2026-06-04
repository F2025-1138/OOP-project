
#ifndef SHOP_H
#define SHOP_H

#include "Product.h"
#include "Cart.h"

class Shop
{
private:
    Cart cart;

public:
    void mainMenu();

    void adminMenu();
    void customerMenu();

    void addProduct();
    void viewProducts();
    void searchProduct();
    void deleteProduct();

    void addToCart();
    void checkout();
};

#endif
