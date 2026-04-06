#include "Customer.h"
#include "Order.h"

Customer::Customer(){
    ID = "";
    name = "";
}

Customer::Customer(const std::string& anID, const std::string& aName){
    ID = anID;
    name = aName;
}

const std::string& Customer::getID()const{
    return ID;
}

const std::string& Customer::getName()const{
    return name;
}

std::list<Order>& Customer::getRentedItems(){
    return rentingItems;
}

std::list<Order>& Customer::getPendingItems(){
    return pendingItems;
}

Order& Customer::getOrder(std::list<Order>& orderList, const std::string& ID){
    std::list<Order>::iterator iter = orderList.begin(); //iterates through order list
    while(iter != orderList.end()){
        if((*iter).getID() == ID){
            break;}
        iter++;
    }
    return (*iter);
}

void Customer::addRented(Order& order){
    if(rentingItems.size() != 0){
        std::list<Order>::iterator iter = rentingItems.begin(); //iterates through all actively rented items
        while(true){
            if(iter == rentingItems.end()){ //if iterator reaches the end, that means that order has the highest item id
                rentingItems.push_back(order); //the order with the highest item id get added to the back
                break;
            }
            if(order.getID() < (*iter).getID()){
                rentingItems.insert(iter, order);
                break;}
            iter++;
        }
    } else {
        rentingItems.push_back(order);
    }
}

void Customer::addPending(Order& order){
    pendingItems.push_back(order);
}

void Customer::removeRented(std::string& ID){
    rentingItems.remove(getOrder(rentingItems, ID));
}

void Customer::removePending(std::string& ID){
    pendingItems.remove(getOrder(pendingItems, ID));
}


bool operator==(const Order& o1, const Order& o2){ //operator== for order class
    if(o1.getID() == o2.getID() && o1.getName() == o2.getName() && o1.getQuan() == o2.getQuan()){
        return true;
    }
    return false;
}
