#ifndef Customer_h
#define Customer_h
#include "Order.h"
#include <string>
#include <list>

class Customer{
public:
    /*Constructors*/
    Customer();
    Customer(const std::string& ID, const std::string& name);
    /*Accessors*/
    const std::string& getID() const;
    const std::string& getName() const;
    std::list<Order>& getRentedItems();
    std::list<Order>& getPendingItems();
    Order& getOrder(std::list<Order>& orderList, const std::string& ID);
    /*Modifiers*/
    void addRented(Order& order);
    void addPending(Order& order);
    void removeRented(std::string& ID);
    void removePending(std::string& ID);

private:
    std::string ID;
    std::string name;
    //* each order contains item ID, and quantity
    std::list<Order> rentingItems;
    std::list<Order> pendingItems;
};

#endif