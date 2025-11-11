#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;

class Shopping;

class Product {
private:
    string id;
    string name;
    float price;
    int quantity;

public:
    friend class Shopping;

    Product():id(""),name(""),price(0.0),quantity(0){}

    Product(string i,string n,float p,int q):id(i),name(n),price(p),quantity(q){}
};

class Shopping {
public:
    void mainMenu();

private:
    void clearInput();
    void adminMenu();
    bool adminLogin();
    void addProduct();
    void viewAllProducts();
    void viewAllCustomers();
    void customerMenu();
    string customerLogin();
    void customerRegister();
    void placeOrder(const string& customerId);
};

void Shopping::clearInput(){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
}

void Shopping::mainMenu(){
    int choice;
    while(true){
        system("cls");
        cout<<"===================================\n";
        cout<<"      ONLINE SHOPPING SYSTEM\n";
        cout<<"===================================\n";
        cout<<"1. Admin\n";
        cout<<"2. Customer\n";
        cout<<"3. Exit\n";
        cout<<"-----------------------------------\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        if(cin.fail()){
            cout<<"\nInvalid input. Please enter a number.\n";
            clearInput();
            system("pause");
            continue;
        }

        switch(choice){
            case 1:
                adminMenu();
                break;
            case 2:
                customerMenu();
                break;
            case 3:
                cout<<"\nThank you for using the system!\n";
                exit(0);
            default:
                cout<<"\nInvalid choice. Please try again.\n";
                system("pause");
        }
    }
}

void Shopping::adminMenu(){
    if(!adminLogin()){
        return;
    }

    int choice;
    while(true){
        system("cls");
        cout<<"===================================\n";
        cout<<"           ADMIN MENU\n";
        cout<<"===================================\n";
        cout<<"1. Add New Product\n";
        cout<<"2. View All Products\n";
        cout<<"3. View All Customers\n";
        cout<<"4. Back to Main Menu\n";
        cout<<"-----------------------------------\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        if(cin.fail()){
            cout<<"\nInvalid input. Please enter a number.\n";
            clearInput();
            system("pause");
            continue;
        }

        switch(choice){
            case 1:
                addProduct();
                break;
            case 2:
                viewAllProducts();
                break;
            case 3:
                viewAllCustomers();
                break;
            case 4:
                return;
            default:
                cout<<"\nInvalid choice. Please try again.\n";
        }
        system("pause");
    }
}

bool Shopping::adminLogin(){
    string userId,password;
    string fileId,filePass;

    system("cls");
    cout<<"===================================\n";
    cout<<"           ADMIN LOGIN\n";
    cout<<"===================================\n";
    cout<<"Enter User ID: ";
    cin>>userId;
    cout<<"Enter Password: ";
    cin>>password;

    ifstream adminFile("admins.txt");
    if(!adminFile){
        cout<<"Error: Cannot open admins.txt file.\n";
        system("pause");
        return false;
    }

    bool found=false;
    while(adminFile>>fileId>>filePass){
        if(fileId==userId&&filePass==password){
            found=true;
            break;
        }
    }
    adminFile.close();

    if(found){
        cout<<"\nLogin Successful!\n";
    }else{
        cout<<"\nInvalid credentials. Please try again.\n";
    }
    system("pause");
    return found;
}

void Shopping::addProduct(){
    Product newProduct;
    system("cls");
    cout<<"===================================\n";
    cout<<"         ADD NEW PRODUCT\n";
    cout<<"===================================\n";
    cout<<"Enter Product ID: ";
    cin>>newProduct.id;
    cout<<"Enter Product Name (use_underscores_for_spaces): ";
    cin>>newProduct.name;
    cout<<"Enter Price: ";
    cin>>newProduct.price;
    cout<<"Enter Quantity: ";
    cin>>newProduct.quantity;

    ofstream productFile("products.txt",ios::app);
    productFile<<newProduct.id<<" "<<newProduct.name<<" "<<newProduct.price<<" "<<newProduct.quantity<<endl;
    productFile.close();

    cout<<"\nProduct added successfully!\n";
}

void Shopping::viewAllProducts(){
    system("cls");
    cout<<"==================================================\n";
    cout<<"                   ALL PRODUCTS\n";
    cout<<"==================================================\n";
    cout<<left<<setw(10)<<"ID"<<setw(25)<<"Name"<<setw(15)<<"Price"<<setw(10)<<"Quantity"<<endl;
    cout<<"--------------------------------------------------\n";

    ifstream productFile("products.txt");
    if(!productFile){
        cout<<"Error opening products file or no products exist.\n";
        return;
    }

    string id,name;
    float price;
    int quantity;
    while(productFile>>id>>name>>price>>quantity){
        cout<<left<<setw(10)<<id<<setw(25)<<name<<setw(15)<<price<<setw(10)<<quantity<<endl;
    }
    productFile.close();
}

void Shopping::viewAllCustomers(){
    system("cls");
    cout<<"===================================\n";
    cout<<"           ALL CUSTOMERS\n";
    cout<<"===================================\n";
    cout<<left<<setw(15)<<"User ID"<<setw(20)<<"Full Name"<<endl;
    cout<<"-----------------------------------\n";

    ifstream customerFile("customers.txt");
    if(!customerFile){
        cout<<"Error opening customers file.\n";
        return;
    }

    string id,pass,fullName;
    while(customerFile>>id>>pass>>fullName){
        cout<<left<<setw(15)<<id<<setw(20)<<fullName<<endl;
    }
    customerFile.close();
}

void Shopping::customerMenu(){
    int choice;
    while(true){
        system("cls");
        cout<<"===================================\n";
        cout<<"           CUSTOMER MENU\n";
        cout<<"===================================\n";
        cout<<"1. Login\n";
        cout<<"2. Register\n";
        cout<<"3. Back to Main Menu\n";
        cout<<"-----------------------------------\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        if(cin.fail()){
            cout<<"\nInvalid input. Please enter a number.\n";
            clearInput();
            system("pause");
            continue;
        }

        switch(choice){
            case 1:{
                string customerId=customerLogin();
                if(!customerId.empty()){
                    placeOrder(customerId);
                }
                break;
            }
            case 2:
                customerRegister();
                break;
            case 3:
                return;
            default:
                cout<<"\nInvalid choice. Please try again.\n";
        }
        system("pause");
    }
}

string Shopping::customerLogin(){
    string userId,password;
    string fileId,filePass,fname,lname;

    system("cls");
    cout<<"===================================\n";
    cout<<"           CUSTOMER LOGIN\n";
    cout<<"===================================\n";
    cout<<"Enter User ID: ";
    cin>>userId;
    cout<<"Enter Password: ";
    cin>>password;

    ifstream customerFile("customers.txt");
    if(!customerFile){
        cout<<"Error: Cannot open customers.txt file.\n";
        return "";
    }

    bool found=false;
    while(customerFile>>fileId>>filePass>>fname>>lname){
        if(fileId==userId&&filePass==password){
            found=true;
            break;
        }
    }
    customerFile.close();

    if(found){
        cout<<"\nLogin Successful!\n";
        system("pause");
        return userId;
    }else{
        cout<<"\nInvalid credentials. Please try again.\n";
        system("pause");
        return "";
    }
}

void Shopping::customerRegister(){
    string userId,password,fullName;
    system("cls");
    cout<<"===================================\n";
    cout<<"       CUSTOMER REGISTRATION\n";
    cout<<"===================================\n";
    cout<<"Enter a new User ID: ";
    cin>>userId;
    cout<<"Enter a Password: ";
    cin>>password;
    cout<<"Enter your Full Name (use_underscores_for_spaces): ";
    cin>>fullName;

    ofstream customerFile("customers.txt",ios::app);
    customerFile<<userId<<" "<<password<<" "<<fullName<<endl;
    customerFile.close();

    cout<<"\nRegistration successful! You can now log in.\n";
}

void Shopping::placeOrder(const string& customerId){
    system("cls");
    viewAllProducts();
    cout<<"\n===================================\n";
    cout<<"           PLACE ORDER\n";
    cout<<"===================================\n";

    vector<pair<string,int>> cart;
    char addMore;
    do{
        string prodId;
        int qty;
        cout<<"\nEnter Product ID to buy: ";
        cin>>prodId;
        cout<<"Enter Quantity: ";
        cin>>qty;

        if(cin.fail()||qty<=0){
            cout<<"Invalid quantity. Please try again.\n";
            clearInput();
            addMore='y';
            continue;
        }

        cart.push_back({prodId,qty});
        cout<<"Add another product? (y/n): ";
        cin>>addMore;
    }while(addMore=='y'||addMore=='Y');

    system("cls");
    cout<<"============================================================\n";
    cout<<"                           INVOICE\n";
    cout<<"============================================================\n";

    float totalAmount=0;
    vector<Product> allProducts;
    ifstream productsIn("products.txt");
    if(!productsIn){
        cout<<"Critical error: products.txt not found.\n";
        return;
    }
    Product tempProduct;
    while(productsIn>>tempProduct.id>>tempProduct.name>>tempProduct.price>>tempProduct.quantity){
        allProducts.push_back(tempProduct);
    }
    productsIn.close();

    ofstream billFile("bill.txt",ios::app);
    billFile<<"----------- BILL FOR CUSTOMER: "<<customerId<<" -----------\n";
    billFile<<left<<setw(10)<<"ID"<<setw(20)<<"Name"<<setw(10)<<"Price"<<setw(10)<<"Qty"<<setw(10)<<"Subtotal"<<endl;

    cout<<left<<setw(10)<<"ID"<<setw(20)<<"Name"<<setw(10)<<"Price"<<setw(10)<<"Qty"<<setw(10)<<"Subtotal"<<endl;
    cout<<"------------------------------------------------------------\n";

    for(const auto& item:cart){
        bool found=false;
        for(auto& product:allProducts){
            if(item.first==product.id){
                found=true;
                if(product.quantity>=item.second){
                    float subtotal=product.price*item.second;
                    totalAmount+=subtotal;
                    product.quantity-=item.second;
                    cout<<left<<setw(10)<<product.id<<setw(20)<<product.name<<setw(10)<<product.price<<setw(10)<<item.second<<setw(10)<<subtotal<<endl;
                    billFile<<left<<setw(10)<<product.id<<setw(20)<<product.name<<setw(10)<<product.price<<setw(10)<<item.second<<setw(10)<<subtotal<<endl;
                }else{
                    cout<<"Sorry, product "<<product.name<<" (ID: "<<product.id<<") is out of stock.\n";
                }
                break;
            }
        }
        if(!found){
            cout<<"Sorry, product with ID "<<item.first<<" was not found in the store.\n";
        }
    }

    ofstream productsOut("products.txt");
    for(const auto& product:allProducts){
        productsOut<<product.id<<" "<<product.name<<" "<<product.price<<" "<<product.quantity<<endl;
    }
    productsOut.close();

    cout<<"------------------------------------------------------------\n";
    cout<<"Total Amount: $"<<fixed<<setprecision(2)<<totalAmount<<endl;
    cout<<"============================================================\n";

    billFile<<"------------------------------------------------------------\n";
    billFile<<"Total Amount: $"<<fixed<<setprecision(2)<<totalAmount<<endl;
    billFile<<"============================================================\n\n";
    billFile.close();

    cout<<"\nOrder placed successfully! Your invoice has been generated in bill.txt.\n";
}

int main(){
    Shopping s;
    s.mainMenu();
    return 0;
}