#include <iostream>
#include <fstream>
#include <cstdlib> // needed for system("cls")
#include <string>
using namespace std;
/*
1-Management
2-Customer
*/
void start();
void management();
void customer();
void addproduct();
void viewallproduct();
void editproduct();
void deleteproduct();
void products();
void lowstock();
void orders();
// Management Menu
const int low_stock = 3;
const int max_buy = 5;
const int low_buy = 1;
const string password = "callmemrzu";
const string datafile = "product1.txt";
int dataitem[1000];
int sr_number;
int low_stock_array[1000];
void management()
{
    int choice;
    cout << "---------------------------" << endl;
    cout << "--------MANAGEMENT---------" << endl;
    cout << "---------------------------" << endl;
    cout << "1- Products" << endl; // for Products (view all,add,edit,delete)
    cout << "2- Orders" << endl;   // for Orders (view all,clear history,sales report)
    cout << "3- Low stock report" << endl;
    cout << "0- Let me go back :)" << endl;
    cout << "Enter Your Choice Here: ";
    cin >> choice;
    switch (choice)
    {
    case 1:
        system("cls");
        products();
        break;
    case 2:
        system("cls");
        orders();
        break;
    case 3:
        system("cls");
        lowstock();
        break;
    case 4:
        system("cls");
        break;
    case 5:
        system("cls");
        break;
    case 6:
        system("cls");
        break;
    case 7:
        system("cls");
        break;
    case 8:
        system("cls");
        break;
    case 0:
        system("cls");
        start();
        break;
    }
}
// for Products (VIEW ALL,ADD,EDIT,DELETE)
void products()
{
    int choice;
    cout << "1-View All Products" << endl;
    cout << "2-Add a new Product" << endl;
    cout << "3-Edit Specific Product" << endl;
    cout << "4-Delete Specific Product" << endl;
    cout << "5-Back" << endl;
    cout << "0-Home" << endl;
    cout << "Enter Your Choice Here: ";
    cin >> choice;
    switch (choice)
    {
    case 1:
        system("cls");
        viewallproduct();
        break;
    case 2:
        system("cls");
        addproduct();
        break;
    case 3:
        system("cls");
        editproduct();
        break;
    case 4:
        system("cls");
        deleteproduct();
        break;
    case 5:
        system("cls");
        management();
        break;
    case 0:
        system("cls");
        start();
        break;
    }
}
// for Product--> view all product
class product
{
public:
    string category, company, features, battery;
    int price, stock;
};
// for Product--> add new product
void addproduct()
{
    product newproduct[1000];
    int i = 0, count=0 ; 
    char choice;
    string line;
    string dataitem;
    fstream file(datafile,ios::in);
    while(getline(file,line))//it will read the record line by line and cont the line
    { 
        i++;
    }
    do
    { 
        sr_number=i+1;
        cout << "Enter Product Category:";
        cin >> newproduct[i].category;
        cout << "Enter Product Comapny Name:";
        cin >> newproduct[i].company;

        cout << "Enter Product Features:";
        cin.ignore();
        getline(cin, newproduct[i].features);

        cout << "Enter Product Battery:";
        cin >> newproduct[i].battery;

        cout << "Enter Product Price:";
        cin >> newproduct[i].price;

        cout << "Enter Product Stock:";
        cin >> newproduct[i].stock;

        fstream product_data(datafile, ios::out | ios::app);
        product_data
        <<sr_number<<"-"
        << newproduct[i].category << "\t" // FIXED: tab, same as the reading code
        << newproduct[i].company << "\t" 
        << newproduct[i].features << "\t" 
        << newproduct[i].battery << "\t" 
        << newproduct[i].price <<"\t" 
        <<newproduct[i].stock << endl;
//for the list of low Stock Product........................
        if(low_stock>=newproduct[i].stock){
        fstream stocklist("low_stock_list.txt",ios::out | ios::app);
        stocklist<< newproduct[i].category << "\t"
        << newproduct[i].company << "\t" 
        << newproduct[i].features << "\t" 
        << newproduct[i].battery << "\t" 
        << newproduct[i].price <<"\t" 
        << newproduct[i].stock << endl;
        }
        cout << "Do you want to ADD another Product(y/n):";
        cin >> choice;
        i++;
    } while (choice == 'y' || choice == 'Y');
    sr_number=sr_number;
}
// for Product--> view all product
void viewallproduct()
{
    string line;int choice;
    cout << "======================================" << endl;
    cout << "       ALL AVAILABLE PRODUCTS         " << endl;
    cout << "======================================" << endl;
    fstream file;
    file.open("product1.txt");
    while (!file.eof())
    {
        getline(file, line);
        cout << line << endl;
    }
    file.close();
    //For BACK
    cout<<"Enter 0 to go back:";
    cin>>choice;
    if(choice==0){ system("cls"); products(); }
    else cout<<"Wrong Data Entery";
}
// for Product--> editing specific product details
void editproduct()
{
    int sr, choice;
    bool found = false;
    string line;
    product p;
    cout << "Enter serial number to edit: ";
    cin >> sr;

    ifstream oldfile(datafile);
    ofstream newfile("temp.txt");

    while (getline(oldfile, line))
    {
        if (atoi(line.c_str()) == sr) // FIXED: atoi does not crash on a blank line
        {
            found = true;
            cout << "Old record: " << line << endl;
            cout << "New Category: ";
            cin >> p.category;
            cout << "New Company: ";
            cin >> p.company;
            cout << "New Features: ";
            cin.ignore();
            getline(cin, p.features);
            cout << "New Battery: ";
            cin >> p.battery;
            cout << "New Price: ";
            cin >> p.price;
            cout << "New Stock: ";
            cin >> p.stock;

            newfile << sr << "-" << p.category << "\t" << p.company << "\t"
                    << p.features << "\t" << p.battery << "\t"
                    << p.price << "\t" << p.stock << endl;
        }
        else
        {
            newfile << line << endl;   // copies the other products so they are not lost
        }
    }

    oldfile.close();
    newfile.close();
    remove("product1.txt"); // you can also write datafile.c_str()
    rename("temp.txt", "product1.txt"); 

    if (found) cout << "Product updated." << endl;
    else cout << "Serial number not found." << endl;

    cout << "Enter 0 to go back: ";
    cin >> choice;
    system("cls");
    products();
}
// for Product--> deleting a product
void deleteproduct()
{
    int sr, choice, newNo = 0;
    bool found = false;
    string line;

    cout << "Enter serial number to delete: ";
    cin >> sr;

    ifstream oldfile("product1.txt");
    ofstream newfile("temp.txt");

    while (getline(oldfile, line))
    {
        if (atoi(line.c_str()) == sr) // FIXED
        {
            found = true;   // skip the deleted product
        }
        else
        {
            newNo++;        // give the next number in order
            newfile << newNo << line.substr(line.find('-')) << endl;
        }
    }

    oldfile.close();
    newfile.close();
    remove("product1.txt");
    rename("temp.txt", "product1.txt");

    if (found) cout << "Product deleted." << endl;
    else cout << "Serial number not found." << endl;

    cout << "Enter 0 to go back: ";
    cin >> choice;
    system("cls");
    products();
}
// For Customer Interaction
void lowstock()
{
    int choice;
    bool found = false;
    string sr, category, company, features, battery, price, stock;

    cout << "------ LOW STOCK REPORT ------" << endl;

    ifstream file("product1.txt");
    while (getline(file, sr, '-'))
    {   // read separately so that stock can be compared on its own
        getline(file, category, '\t');
        getline(file, company, '\t');
        getline(file, features, '\t');
        getline(file, battery, '\t');
        getline(file, price, '\t');
        getline(file, stock);

        if (atoi(stock.c_str()) <= low_stock) // FIXED
        {
            cout << sr << "- " << company << " " << category
                 << " | Stock: " << stock << endl;
            found = true;
        }
    }

    if (!found) cout << "No product is low on stock." << endl;

    cout << "Enter 0 to go back: ";
    cin >> choice;
    system("cls");
    management();
}
//Buy Product
void buyProduct()
{
    int wanted, qty;
    bool bought = false;
    string sr, category, company, features, battery, price, stock;

    cout << "Enter serial number to buy (0 = skip): ";
    cin >> wanted;
    if (wanted == 0) return;
    cout << "Quantity: ";
    cin >> qty;

    if (qty < low_buy || qty > max_buy)
    {
        cout << "You can buy 1 to " << max_buy << " items." << endl;
        return;
    }

    ifstream oldfile("product1.txt");
    ofstream newfile("temp.txt");

    while (getline(oldfile, sr, '-'))
    {
        getline(oldfile, category, '\t');
        getline(oldfile, company, '\t');
        getline(oldfile, features, '\t');
        getline(oldfile, battery, '\t');
        getline(oldfile, price, '\t');
        getline(oldfile, stock);

        int left = atoi(stock.c_str());

        if (atoi(sr.c_str()) == wanted && left >= qty)
        {
            left = left - qty;
            bought = true;
            int bill = qty * atoi(price.c_str());
            cout << "Your bill is Rs. " << bill << endl;

            ofstream orders("orders.txt", ios::app);
            orders << company << "\t" << category << "\t"
                   << qty << "\t" << bill << endl;
        }

        newfile << sr << "-" << category << "\t" << company << "\t"
                << features << "\t" << battery << "\t"
                << price << "\t" << left << endl;
    }

    oldfile.close();
    newfile.close();
    remove("product1.txt");
    rename("temp.txt", "product1.txt");

    if (!bought) cout << "Wrong serial number or not enough stock." << endl;
}
// Customer Menu
void customer()//using claude
{
    int choice, budget, found = 0;
    string name, sr, category, company, features, battery, price, stock;

    cout << "Hello! How can I help you?" << endl;
    cout << "1- Show mobiles in my budget" << endl;
    cout << "2- I want a specific company" << endl;
    cout << "0- Back" << endl;
    cin >> choice;

    if (choice == 1)
    {
        cout << "Your Budget?";
        cin >> budget;
    }
    else if (choice == 2)
    {
        cout << "Which Company?";
        cin >> name;
    }
    else
    {
        system("cls");
        start();
        return;
    }

    ifstream file("product1.txt");
    while (getline(file, sr, '-'))   // read one product, field by field
    {
        getline(file, category, '\t');
        getline(file, company, '\t');
        getline(file, features, '\t');
        getline(file, battery, '\t');
        getline(file, price, '\t');
        getline(file, stock);

        bool match = false;
        if (choice == 1 && atoi(price.c_str()) <= budget) match = true; // FIXED
        if (choice == 2 && company == name) match = true;

        if (match && atoi(stock.c_str()) > 0) // FIXED
        {
            cout << sr << "- " << company << " " << category << " | " << features
            << " | " << battery << " | Rs. " << price << endl;
            found++;
        }
    }
    file.close(); // FIXED: close before buyProduct replaces the file

    if (found == 0) cout << "Sorry, nothing matches." << endl;
    if (found > 0) buyProduct();
    cout << "Enter 0 to go back: ";
    cin >> choice;
    system("cls");
    start();
}
//for orders
void orders()
{
    int choice;
    string company, category, qty, bill;

    cout << "1- View All Orders" << endl;
    cout << "2- Sales Report" << endl;
    cout << "3- Clear History" << endl;
    cout << "0- Back" << endl;
    cin >> choice;

    if (choice == 1 || choice == 2)
    {
        ifstream file("orders.txt");
        int count = 0, units = 0, sales = 0;

        while (getline(file, company, '\t'))
        {
            getline(file, category, '\t');
            getline(file, qty, '\t');
            getline(file, bill);

            count++;
            units = units + atoi(qty.c_str());
            sales = sales + atoi(bill.c_str());

            if (choice == 1)
                cout << company << " " << category << " | Qty: " << qty
                     << " | Rs. " << bill << endl;
        }

        if (choice == 2)
        {
            cout << "Total orders: " << count << endl;
            cout << "Items sold: " << units << endl;
            cout << "Total sales: Rs. " << sales << endl;
        }
        else if (count == 0) cout << "No orders yet." << endl;
    }
    else if (choice == 3)
    {
        ofstream file("orders.txt");   // write mode empties the file
        cout << "History cleared." << endl;
    }
    else
    {
        system("cls");
        management();
        return;
    }

    cout << "Enter 0 to go back: ";
    cin >> choice;
    system("cls");
    orders();
}
// Starting Menu
void start()
{
    int choice;
    string pass;
    cout << "--------------------------------" << endl;
    cout << "--------------------------------" << endl;
    cout << " YOUR SHOP ASSISTANT IS HERE :)" << endl;
    cout << "--------------------------------" << endl;
    cout << "--------------------------------" << endl;
    cout << "1- Customer - Shop Now Buddy\n";
    cout << "2- Management Work - Manage me Dude\n";
    cout << "0- Let me Exit Now :)\n";
    cout << "Enter your choice:";
    cin >> choice;
    switch (choice)
    {
    case 1:
        system("cls");
        customer();
        break;
    case 2:
    {
        system("cls");
        cout << "Enter Management Password:";
        cin >> pass;
        if (password == pass)
        {
            system("cls");
            management();
        }
        else
        {
            system("cls");
            cout << "Incorrect Password" << endl;
            start();
        }
    }
    break;
    }
}
int main()
{
    start();
    return 0;
}