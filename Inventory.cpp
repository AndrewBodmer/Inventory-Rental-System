#include "Inventory.h"
#include <cstdlib>

Inventory::Inventory(){
    ID = "";
    quantity = 0;
    name = "";
}

Inventory::Inventory(const std::string& anID, const std::string& aQuantity, const std::string& aName){
    ID = anID;
    name = aName;
    quantity = atoi(aQuantity.c_str());
}

const std::string& Inventory::getID()const{
    return ID;
}

const std::string& Inventory::getName()const{
    return name;
}

int Inventory::getQuantity()const{
    return quantity;
}

std::list<Order>& Inventory::getCurrentRenters(){
    return activeCustomers;
}

std::list<Order>& Inventory::getWaitList(){
    return waitList;
}

Order& Inventory::getOrder(std::list<Order>& orderList, const std::string& ID){
    std::list<Order>::iterator iter = orderList.begin(); //iterates through list of orders
    while(iter != orderList.end()){
        if((*iter).getID() == ID){
            break;}
        iter++;
    }
    return (*iter);
}

void Inventory::removeQuantity(int num){
    quantity -= num;
}

void Inventory::addQuantity(int num){
    quantity += num;
}

void Inventory::addCustomer(Order& order){
    if(activeCustomers.size() != 0){ //checks if item has any active customers
        std::list<Order>::iterator iter = activeCustomers.begin();
        while(true){
            if(iter == activeCustomers.end()){ //if iterator makes it to the end of the list, customer has the current highest ID
                activeCustomers.push_back(order); //customer with the highest ID is added to the back
                break;
            }
            if(order.getID() < (*iter).getID()){
                activeCustomers.insert(iter, order);
                break;}
            iter++;
        }
    } else {
        activeCustomers.push_back(order);
    }
}

void Inventory::addWaiter(Order& order){
    waitList.push_back(order);
}

void Inventory::removeCustomer(Order& order){
    activeCustomers.remove(order);
}
