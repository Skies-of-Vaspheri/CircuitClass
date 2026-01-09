#ifndef Parallel_H_INC
#define Parallel_H_INC
#include <cmath>

#include "circuitClass.hpp"
#include "linkedList.hpp"

class Parallel : public Circuit {
    //Container for all the objects making up this Parallel set
    LinkedList<Circuit*> set;
public:
    //Default constructor
    Parallel(): Circuit(), set(){}

    //bool Constructor
    Parallel(double r): Circuit(r), set() {}
    //Input Constructor
    Parallel(double r, double v): Circuit(r, v), set() {}

    ~Parallel() = default;

    //Append New Node
    //If things crash later its because of ownership issues here
    //the newTerm variable might try to delete its pointer data while
    //still in use, look out for that
    void operator+=(Circuit* newTerm) override{
        newTerm -> nest();
        set += newTerm;
        newTerm->setShell(this);
        refreshCircuit();
        return;
    };

    //increment nest level (recursive for emmbedded sets)
    void nest() override {
        Circuit::nest();
        for (size_t i = 0; i < set.getCount(); i++) {
            set[i] -> nest();
        }
        return;
    }

    //Updates this Parallel's resistance and passes it along outwards
    double updateResistance() override {
        double tot = 0;
        for (size_t i = 0; i < set.getCount(); i++) { 
            tot += 1/(set[i] -> updateResistance());
        }
        tot = 1/tot;
        Circuit::setRes(tot, false);
        return tot;
    }

    //Updates this Parallel's resistance and passes it along outwards
    void updateVC() override {
        Circuit::updateVC();
        const double volt = getVolt();
        for (size_t i = 0; i < set.getCount(); i++) { 
            set[i] -> setVolt(volt, false);
            set[i] ->setCurr(volt / set[i] -> getRes(), false);
            set[i] -> updateVC();
        }
        return;
    }


    //Print method
    virtual std::ostream& print(std::ostream& out) {
        for (size_t i = 0; i < getNest(); i++) {
            std::cout << "  ";
        }
        std::cout << "[P]: R - " << getRes() << " Ohms, V - " << getVolt() 
                  << " Volts, I - " << getCurr() << " Amps\n"; 
        for (size_t i = 0; i < set.getCount(); i++) { 
            set[i] -> print(out);
        }
        return out;
    };

};

#endif
