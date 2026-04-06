#ifndef Order_h
#define Order_h
#include <string>

class Order{
public:
    /*Constructors*/
    Order(std::string& anID, std::string& aName, std::string& quan) {ID = anID; name = aName; quantity = quan;} //Will be used for inventory
    Order() {ID = ""; quantity = "";}
    /*Accessors*/
    const std::string& getID() const {return ID;}
    const std::string& getName() const {return name;}
    const std::string& getQuan() const {return quantity;}
private:
    std::string ID;
    std::string name;
    std::string quantity;
};

bool operator==(const Order& o1, const Order& o2);

#endif