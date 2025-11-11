# Online Shopping Management System (C++ OOP Project)

This is a console-based Online Shopping System developed using **C++ and Object-Oriented Programming (OOP)** principles. The system allows **admins** to manage products and **customers** to shop by browsing items, placing orders, and receiving invoices. All data is stored using **text files**, ensuring data persistence without a database.

---

## Features

### Admin
- Secure Login
- Add New Products
- View All Products
- View Registered Customers

### Customer
- Register and Login
- Browse Products
- Place Orders for Multiple Items
- Automatically Receive Invoice (Stored in `bill.txt`)
- Stock Updates After Purchase

---

## Data Storage Files
| File | Purpose |
|------|---------|
| `admins.txt` | Admin login credentials |
| `products.txt` | Product ID, Name, Price, Quantity |
| `customers.txt` | Customer accounts and details |
| `bill.txt` | Generated invoices for orders |

---

## How to Run
```bash
g++ shopping.cpp -o shopping
./shopping
