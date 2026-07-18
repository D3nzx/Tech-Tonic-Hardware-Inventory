# Tech Tonic - Hardware Sale Inventory

Tech Tonic is a C++ console-based point-of-sale and inventory management system for a hardware store. It helps users manage products, process purchases, and store sales records.

## What the system can do

- Add, edit, and remove inventory items
- Track item quantity and price
- Process customer purchases
- Calculate total cost and change
- Save and load inventory and sales data from text files
- View basic sales records and manage transaction history

## Project files

- HardwareSaleInventory.cpp - main source code
- inventory.txt - saved inventory data
- sales_records.txt - saved sales records
- README.md - project documentation

## How to run

### Windows with g++
```bash
g++ -std=c++17 -O2 -o HardwareSaleInventory HardwareSaleInventory.cpp
./HardwareSaleInventory