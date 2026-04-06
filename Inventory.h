#ifndef Inventory_h
#define Inventory_h
#include <string>
#include <list>
#include "Customer.h"
#include "Order.h"

class Inventory{
public:
    /*Constructors*/
    Inventory();
    Inventory(const std::string& ID, const std::string& quantity, const std::string& name);
    /*Accessors*/
    const std::string& getID() const;
    const std::string& getName() const;
    int getQuantity() const;
    std::list<Order>& getCurrentRenters();
    std::list<Order>& getWaitList();
    Order& getOrder(std::list<Order>& orderList, const std::string& ID);
    /*Modifiers*/
    void addQuantity(int num);
    void removeQuantity(int num);
    void addCustomer(Order& order);
    void addWaiter(Order& order);
    void removeCustomer(Order& order);

private:
    std::string ID;
    std::string name;
    int quantity; //Amount of item in stock
    //* each order contains customer ID, customer name, and quantity of item rented
    std::list<Order> activeCustomers;
    std::list<Order> waitList;
};

#endif