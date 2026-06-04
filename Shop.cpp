
#include "Shop.h"

#include <fstream>
#include <iomanip>

void Shop::mainMenu()
{
    int choice;

    do
    {
        cout << "\n========== SHOP MANAGEMENT SYSTEM ==========\n";

        cout << "1. Admin\n";
        cout << "2. Customer\n";
        cout << "3. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            adminMenu();
            break;

        case 2:
            customerMenu();
            break;

        case 3:
            cout << "Program Closed.\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    }while(choice != 3);
}

void Shop::adminMenu()
{
    int choice;

    do
    {
        cout << "\n========== ADMIN MENU ==========\n";

        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Delete Product\n";
        cout << "5. Back\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            addProduct();
            break;

        case 2:
            viewProducts();
            break;

        case 3:
            searchProduct();
            break;

        case 4:
            deleteProduct();
            break;

        case 5:
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    }while(choice != 5);
}

void Shop::customerMenu()
{
    int choice;

    do
    {
        cout << "\n========== CUSTOMER MENU ==========\n";

        cout << "1. View Products\n";
        cout << "2. Add To Cart\n";
        cout << "3. Show Cart\n";
        cout << "4. Checkout\n";
        cout << "5. Back\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            viewProducts();
            break;

        case 2:
            addToCart();
            break;

        case 3:
            cart.showCart();
            break;

        case 4:
            checkout();
            break;

        case 5:
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    }while(choice != 5);
}

void Shop::addProduct()
{
    int id, quantity;
    string name;
    float price;

    cout << "Enter Product ID: ";
    cin >> id;

    cin.ignore();

    cout << "Enter Product Name: ";
    getline(cin, name);

    cout << "Enter Product Price: ";
    cin >> price;

    cout << "Enter Quantity: ";
    cin >> quantity;

    ofstream fout("products.txt", ios::app);

    if(!fout)
    {
        cout << "File Error!\n";
        return;
    }

    fout << id << "|"
         << name << "|"
         << price << "|"
         << quantity << endl;

    fout.close();

    cout << "Product Added Successfully.\n";
}

void Shop::viewProducts()
{
    ifstream fin("products.txt");

    if(!fin)
    {
        cout << "No Products File Found!\n";
        return;
    }

    int id, quantity;
    float price;

    string name;
    string temp;

    cout << "\nID\tNAME\tPRICE\tQUANTITY\n";

    while(getline(fin, temp, '|'))
    {
        id = stoi(temp);

        getline(fin, name, '|');

        getline(fin, temp, '|');
        price = stof(temp);

        getline(fin, temp);
        quantity = stoi(temp);

        Product p(id, name, price, quantity);

        p.display();
    }

    fin.close();
}

void Shop::searchProduct()
{
    int searchId;

    cout << "Enter Product ID: ";
    cin >> searchId;

    ifstream fin("products.txt");

    if(!fin)
    {
        cout << "File Error!\n";
        return;
    }

    int id, quantity;
    float price;

    string name;
    string temp;

    bool found = false;

    while(getline(fin, temp, '|'))
    {
        id = stoi(temp);

        getline(fin, name, '|');

        getline(fin, temp, '|');
        price = stof(temp);

        getline(fin, temp);
        quantity = stoi(temp);

        if(id == searchId)
        {
            Product p(id, name, price, quantity);

            cout << "\nProduct Found:\n";
            p.display();

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "Product Not Found!\n";
    }

    fin.close();
}

void Shop::deleteProduct()
{
    int deleteId;

    cout << "Enter Product ID To Delete: ";
    cin >> deleteId;

    ifstream fin("products.txt");
    ofstream fout("temp.txt");

    if(!fin || !fout)
    {
        cout << "File Error!\n";
        return;
    }

    int id, quantity;
    float price;

    string name;
    string temp;

    bool found = false;

    while(getline(fin, temp, '|'))
    {
        id = stoi(temp);

        getline(fin, name, '|');

        getline(fin, temp, '|');
        price = stof(temp);

        getline(fin, temp);
        quantity = stoi(temp);

        if(id != deleteId)
        {
            fout << id << "|"
                 << name << "|"
                 << price << "|"
                 << quantity << endl;
        }
        else
        {
            found = true;
        }
    }

    fin.close();
    fout.close();

    remove("products.txt");
    rename("temp.txt", "products.txt");

    if(found)
    {
        cout << "Product Deleted Successfully.\n";
    }
    else
    {
        cout << "Product Not Found!\n";
    }
}

void Shop::addToCart()
{
    int searchId;

    cout << "Enter Product ID: ";
    cin >> searchId;

    ifstream fin("products.txt");

    if(!fin)
    {
        cout << "File Error!\n";
        return;
    }

    int id, quantity;
    float price;

    string name;
    string temp;

    bool found = false;

    while(getline(fin, temp, '|'))
    {
        id = stoi(temp);

        getline(fin, name, '|');

        getline(fin, temp, '|');
        price = stof(temp);

        getline(fin, temp);
        quantity = stoi(temp);

        if(id == searchId)
        {
            Product p(id, name, price, quantity);

            cart.addToCart(p);

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "Product Not Found!\n";
    }

    fin.close();
}

void Shop::checkout()
{
    cout << "\n========== BILL ==========\n";

    cart.showCart();

    cout << "\nTotal Bill: " << cart.totalBill() << endl;

    cout << "Payment Successful.\n";
}
