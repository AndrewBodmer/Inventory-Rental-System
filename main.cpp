#include "Inventory.h"
#include "Customer.h"
#include "Order.h"
#include <list>
#include <iostream>
#include <fstream>
#include <cstdlib>

void addToInvenList(const Inventory& item, std::list<Inventory>& inventory){
    if(inventory.size() > 0){ //checks if inventory list is empty
        std::list<Inventory>::iterator iter = inventory.begin(); //iterates through list of all inventory items
        while(true){
            if(iter == inventory.end()){ //checks if iterator gets to the end of the list, meaning item currently has the highest ID 
                inventory.push_back(item); //if so, item is put in the back of the list
                break;}
            if(item.getID() < (*iter).getID()){ //sorts item by ID, lowest to highest
                inventory.insert(iter, item);
                break;}
            iter++;
        }
    } else {
        inventory.push_back(item); //if item list is empty, item will be added
    }
}

void addToCustomerList(const Customer& customer, std::list<Customer>& customerList){
    if(customerList.size() > 0){ //checks if customer list is empty
        std::list<Customer>::iterator iter = customerList.begin(); //iterates through list of all active customers
        while(true){
            if(iter == customerList.end()){ //checks if iterator gets to the end of the list, meaning customer currently has the highest ID 
                customerList.push_back(customer); //if so, customer is put in the back of the list
                break;}
            if(customer.getID() < (*iter).getID()){ //sorts customer by ID, lowest to highest
                customerList.insert(iter, customer);
                break;}
            iter++;
        }
    } else {
        customerList.push_back(customer); //if customer list is empty, customer will be added
    }
}

bool doesItemExist(std::list<Inventory>& inventory, const std::string& iID){
    std::list<Inventory>::iterator iter = inventory.begin(); //iterates through list of all inventory items
    while(iter != inventory.end()){
        if((*iter).getID() == iID){ //checks if iterator's ID is equal to the inputted ID, meaning item has been found
            return true;}
        iter++;
    }
    return false; //if iterator makes it to the end, the item does not exist in the list
}

bool doesCustomerExist(std::string& ID, std::list<Customer>& customers){
    std::list<Customer>::iterator iter = customers.begin(); //iterates through list of all active customers
    while(iter != customers.end()){
        if((*iter).getID() == ID){ //checks if iterator's ID is equal to the inputted ID, meaning customer has been found
            return true;}
        iter++;
    } //if iterator makes it to the end, the customer does not exist in the list
    return false;
}

bool doesCustHaveItem(Customer& customer, const std::string& iID){ //checks if the customer actually has that item
    std::list<Order>::iterator iter = customer.getRentedItems().begin(); //iterates through list of all the customer's active rentals
    while(iter != customer.getRentedItems().end()){ 
        if((*iter).getID() == iID){ //checks if iterator's ID is equal to the inputted ID, meaning item has been found
            return true;}
        iter++;
    } //if iterator makes it to the end, the customer does not have the item
    std::cerr << "Customer " << customer.getID() << " attempted to return item " << iID << " which she/he did not rent." << std::endl;
    return false;
}

Inventory& getItem(const std::string& ID, std::list<Inventory>& inventory){
    std::list<Inventory>::iterator iter = inventory.begin(); //iterates through list of all inventory items
    while(iter != inventory.end()){
        if((*iter).getID() == ID){ //checks if iterator's ID is equal to the inputted ID, meaning item has been found
            break;}
        iter++;
    }
    return (*iter);
}

Customer& getCustomer(const std::string& ID, std::list<Customer>& customers){
    std::list<Customer>::iterator iter = customers.begin(); //iterates through list of all active customers
    while(iter != customers.end()){
        if((*iter).getID() == ID){ //checks if iterator's ID is equal to the inputted ID, meaning customer has been found
            break;}
        iter++;
    }
    return (*iter);
}

void rentItem(Order& invenOrder, Order& custOrder, Customer& customer, Inventory& item){
    int q = atoi(invenOrder.getQuan().c_str());
    if(item.getQuantity() >= q){ //checks if item has a sufficient quantity, if so item can be rented
        item.removeQuantity(q);
        item.addCustomer(invenOrder);
        customer.addRented(custOrder);
    } else { //checks if item has a sufficient quantity, if not order will be added to pending lists
        item.addWaiter(invenOrder);
        customer.addPending(custOrder);
    }
}

void returnItem(Inventory& item, Customer& customer, Order& order){
    item.addQuantity(atoi(order.getQuan().c_str()));
    item.removeCustomer(order);
    Order& nextItemOrder = item.getWaitList().front();
    if(customer.getPendingItems().size() != 0){ //checks if customer has any pending rentals, if so the next up will be rented
        Order& nextCustomerOrder = customer.getPendingItems().front();
        int orderQuan = atoi(nextCustomerOrder.getQuan().c_str());
        if(orderQuan <= item.getQuantity()){ //checks if item has a sufficient quantity, if so item can be rented
            rentItem(nextItemOrder, nextCustomerOrder, customer, item);
            customer.getPendingItems().pop_front();
            item.getWaitList().pop_front();
        }
    }
}

void readInventoryFile(std::ifstream& input, std::list<Inventory>& inventory){
    std::string temp, ID, quantity, name;
    int i=0; //used to tell if current word is an item ID, quantity, or name
    while(input >> temp){
        if(i==0){ //checks if current word is an ID
            ID = temp;
            if(ID[0] != 'T'){ //checks for valid item ID
                std::cerr << "Invalid inventory ID " << ID << " found in the inventory file." << std::endl;
                input >> temp;
                input >> temp;
                i = 0;
                continue;
            } else if(ID.length() != 5){ //checks for valid item ID
                std::cerr << "Invalid inventory ID " << ID << " found in the inventory file." << std::endl;
                input >> temp;
                input >> temp;
                i = 0;
                continue;
            }
        } else if(i==1){ //checks if current word is a quantity
            quantity = temp;
            if (quantity[0] == '-'){ //checks for valid quantity (>0)
                std::cerr << "Invalid inventory ID " << ID << " found in the inventory file." << std::endl;
                input >> temp;
                i = 0;
                continue;
            } else if(quantity == "0"){ //checks for valid quantity (>0)
                std::cerr << "Invalid inventory ID " << ID << " found in the inventory file." << std::endl;
                input >> temp;
                i = 0;
                continue;
            }
        } else if(i==2){ //checks if current word is a name
            name = temp;
            Inventory currentItem = Inventory(ID, quantity, name);
            addToInvenList(currentItem, inventory);
            i=-1;
        }
    i++;
    }
}

void readCustomerFile(std::ifstream& input, std::list<Customer>& customers, std::list<Inventory>& inventory){
    std::string temp, cID, action, timestamp, quantity, iID, name; //cID = customer ID; iID = item ID (or inventory ID)
    int i=0; //used to tell if the current word in reading is a customer ID, action, timestamp, quantity, or item ID, or name
    while(input >> temp){
        if(i==0){ //checks if current word is a customer ID
            cID = temp;
            if(cID[0] != 'C'){ //checks for valid customer ID
                std::cerr << "Invalid customer information found for ID " << cID << " in the customer file." << std::endl;
                input >> temp; input >> temp; input >> temp; input >> temp; input >> temp;
                i = 0;
                continue;
            } else if(cID.length() != 5){ //checks for valid customer ID
                std::cerr << "Invalid customer information found for ID " << cID << " in the customer file." << std::endl;
                input >> temp; input >> temp; input >> temp; input >> temp; input >> temp;
                i = 0;
                continue;
            } 
        } else if (i==1){ //checks if current word is an action
            action = temp;
        } else if (i==2){ //checks if current word is a timestamp
            timestamp = temp;
        } else if (i==3){ //checks if current word is a quantity
            quantity = temp;
            if (quantity[0] == '-'){ //checks for valid quantity (>0)
                std::cerr << "Invalid request from customer " << cID << "." << std::endl;
                input >> temp; input >> temp;
                i = 0;
                continue;
            } else if(quantity == "0"){ //checks for valid quantity (>0)
                std::cerr << "Invalid request from customer " << cID << "." << std::endl;
                input >> temp; input >> temp;
                i = 0;
                continue;
            }
        } else if (i==4){ //checks if current word is an item ID
            iID = temp;
        } else if (i==5){ //checks if current word is a name
            name = temp;
            if(!doesCustomerExist(cID, customers)){
                addToCustomerList(Customer(cID, name), customers);
            }
            if(action == "rent"){
                Order invenOrder = Order(cID, name, quantity); //will be used for inventory data
                Order customerOrder = Order(iID, name, quantity); //will be used for customer data
                if(doesItemExist(inventory, iID)){ //checks if the item is valid (ID exists and is in inventory)
                    rentItem(invenOrder, customerOrder, getCustomer(cID, customers), getItem(iID, inventory));
                } else if(!doesItemExist(inventory, iID)){
                    std::cerr << "Customer " << cID << " requested item " << iID << " which is not in the inventory." << std::endl;
                }
            } else if(action == "return"){
                if(doesItemExist(inventory, iID) && doesCustHaveItem(getCustomer(cID, customers), iID)){ //checks if the item exists and if the customer has it
                    getCustomer(cID, customers).removeRented(iID); //removes item from customer's data
                    returnItem(getItem(iID, inventory), getCustomer(cID, customers), getItem(iID, inventory).getOrder(getItem(iID, inventory).getCurrentRenters(), cID));
                } else if(!doesItemExist(inventory, iID)){
                    std::cerr << "Customer " << cID << " attempted to return item " << iID << " which is not in the inventory." << std::endl;
                }
            }
            i = -1;
        }
        i++;
    }
}

void outputInventoryData(std::ofstream& output, std::list<Inventory>& inventory){
    std::list<Inventory>::iterator iter = inventory.begin(); //iterates through list of all inventory items
    while(iter != inventory.end()){
        output << iter->getID() << " " << iter->getQuantity() << " available " << iter->getName() << std::endl;
        if(iter->getCurrentRenters().size() > 0){ //checks if item has any active rentals
            output << "Rental Customers: ";
            std::list<Order>::iterator aIter = iter->getCurrentRenters().begin(); //iterates through active customers
            while(aIter != iter->getCurrentRenters().end()){
                output << aIter->getID() << " " << aIter->getName() << " (" << aIter->getQuan() << ") ";
                aIter++;
            }
            output << std::endl;
        }
        if(iter->getWaitList().size() > 0){ //checks if item has any pending rentals
            output << "Pending Customers: ";
            std::list<Order>::iterator pIter = iter->getWaitList().begin(); //iterates through pending customers
            while(pIter != iter->getWaitList().end()){
                output << pIter->getID() << " " << pIter->getName() << " (" << pIter->getQuan() << ") ";
                pIter++;
            }
            output << std::endl;
        }
        output << std::endl;
        iter++;
    }
}

void outputCustomerData(std::ofstream& output, std::list<Customer>& customers){
    std::list<Customer>::iterator iter = customers.begin(); //iterates through all customers
    while(iter != customers.end()){
        if(iter->getRentedItems().size() > 0 || iter->getPendingItems().size() > 0){ //checks if customer has any active or pendng rentals
            output << iter->getID() << " " << iter->getName() << std::endl;
            if(iter->getRentedItems().size() > 0){ //checks if customer has any active rentals
                output << "Rentals: ";
                std::list<Order>::iterator aIter = iter->getRentedItems().begin(); //Iterates through active orders
                while(aIter != iter->getRentedItems().end()){
                    output << aIter->getID() << " (" << aIter->getQuan() << ") ";
                    aIter++;
                }
                output << std::endl;
            }
            if(iter->getPendingItems().size() > 0){ //checks if customer has any pending rentals
                output << "Pending: ";
                std::list<Order>::iterator pIter = iter->getPendingItems().begin(); //Iterates through pending orders
                while(pIter != iter->getPendingItems().end()){
                    output << pIter->getID() << " (" << pIter->getQuan() << ") ";
                    pIter++;
                }
                output << std::endl;
            }
            output << std::endl;
        }
        iter++;
    }
}

int main(int argc, char* argv[]){
    if(argc != 5){
        std::cerr << "Please Input Four Valid Files" << std::endl;
        return 1;}

    /*Declarations*/
    std::ifstream inventoryInput, customerInput;
    std::ofstream inventoryOutput, customerOutput;
    std::list<Inventory> itemsList;
    std::list<Customer> customersList; //Only active customers

    /*Initializing*/
    inventoryInput.open(argv[1]);
    customerInput.open(argv[2]);
    inventoryOutput.open(argv[3]);
    customerOutput.open(argv[4]);

    /*File Checking*/
    if (!inventoryInput.good()){ //checks for valid input file
        std::cerr << "Invalid Inventory Input File" << std::endl;
        return 1;}
    if (!customerInput.good()){ //checks for valid input file
        std::cerr << "Invalid Customer Input File" << std::endl;
        return 1;}
    if (!inventoryOutput.good()){ //checks for valid output file
        std::cerr << "Invalid Inventory Output File" << std::endl;
        return 1;}
    if (!customerOutput.good()){ //checks for valid output file
        std::cerr << "Invalid Customer Output File" << std::endl;
        return 1;}

    /*Read Files*/
    readInventoryFile(inventoryInput, itemsList);
    readCustomerFile(customerInput, customersList, itemsList);

    /*Output*/
    outputInventoryData(inventoryOutput, itemsList);
    outputCustomerData(customerOutput, customersList);
    return 0;
}