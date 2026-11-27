#include <iostream>
class Warehouse;
class Shipment{
    std::string trackID;
    std::string Destination;
    double weight;
    double Cost;
public:
    //Constructor:
    Shipment(std::string trackID,
             std::string Destination,
             double weight,
             double Cost){
        this->trackID= trackID;
        this-> Destination =Destination;
        this-> weight =weight;
        this-> Cost =Cost;
    }
    friend void ban (Shipment, Warehouse  );
    void show (){
        std::cout << "trackID:" << trackID << std::endl;
        std::cout << "Destination:" << Destination << std::endl;
        std::cout << "weight: kg" << weight  << std::endl;
        std::cout << "Cost: $" << Cost << std::endl;
    }
    friend class  Warehouse;
};

class Warehouse {
    std::string name;
    std::string country;
public:
    Warehouse(std::string name,
              std::string country){
        this->name =name;
        this->country=country;
    }
    // We need now to have access to members of
    //class Shipment!
    void updatecost(Shipment&s, double newcost){
        s.Cost = newcost;
    }
    friend void ban (Shipment, Warehouse  );
};

void ban (Shipment s, Warehouse w )
{
    if ((s.Cost/ s.weight < 1) || w.country [0] == 'R')
        std::cout<< " Ban product" << std::endl;
    else std::cout<< "NOT Ban product" << std::endl;
}

 

// We need a function that calculate Cost/weight and ban the product if it was less than 1$. We are not interested to have it as a function member. Is this possible? Yes. it is called friend function! Can our function function be friend of two or more class!? Yes!

int main() {
    Shipment s ("G128", "Rome", 8, 120 );
    s.show();
    Warehouse m ("main", "Romania");
    m.updatecost(s, 180);
    s.show();
    ban(s, m);
    return 0;
}

// A fiend function in Warehouse (which is friend class of Shipment) IS NOT friend function of
// Shipment! That function has only access to protected, private, public members of Warehouse. That function is not a member of
//Warehouse!
