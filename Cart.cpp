
#include "Cart.h"

Cart::Cart()
{
    count = 0;
}

void Cart::addToCart(Product p)
{
    if(count < 50)
    {
        items[count] = p;
        count++;

        cout << "Product Added To Cart.\n";
    }
    else
    {
        cout << "Cart Full!\n";
    }
}

void Cart::showCart()
{
    if(count == 0)
    {
        cout << "Cart Empty!\n";
        return;
    }

    cout << "\n======= CART =======\n";

    for(int i=0; i<count; i++)
    {
        items[i].display();
    }
}

float Cart::totalBill()
{
    float total = 0;

    for(int i=0; i<count; i++)
    {
        total += items[i].getPrice();
    }

    return total;
}
