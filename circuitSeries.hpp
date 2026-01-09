#ifndef Series_H_INC
#define Series_H_INC
#include <cmath>

#include "circuitClass.hpp"
#include "linkedList.hpp"

class Series : public Circuit {
    //Container for all the objects making up this series
    LinkedList<Circuit*> sequence;
public:
    //Default constructor
    Series(): Circuit(), sequence(){}

    //Resistance Constructor
    Series(double r): Circuit(r), sequence() {}
    //Input Constructor
    Series(double r, double v): Circuit(r, v), sequence() {}

    ~Series() = default;

    //Append New Node
    //If things crash later its because of ownership issues here
    //the newTerm variable might try to delete its pointer data while
    //still in use, look out for that
    void operator+=(Circuit* newTerm) override{
        newTerm -> nest();
        sequence += newTerm;
        newTerm->setShell(this);
        refreshCircuit();
        return;
    };

    //increment nest level (recursive for emmbedded sets)
    void nest() override {
        Circuit::nest();
        for (size_t i = 0; i < sequence.getCount(); i++) {
            sequence[i] -> nest();
        }
        return;
    }

    //Updates this series's resistance and passes it along outwards
    double updateResistance() override {
        double tot = 0;
        for (size_t i = 0; i < sequence.getCount(); i++) { 
            tot += sequence[i] -> updateResistance();
        }
        Circuit::setRes(tot, false);
        return tot;
    }

    //Updates this series's resistance and passes it along outwards
    void updateVC() override {
        Circuit::updateVC();
        const double curr = getCurr();
        for (size_t i = 0; i < sequence.getCount(); i++) { 
            sequence[i] -> setCurr(curr, false);
            sequence[i] ->setVolt(curr * sequence[i] -> getRes(), false);
            sequence[i] -> updateVC();
        }
        return;
    }


    //Print method
    virtual std::ostream& print(std::ostream& out) {
        for (size_t i = 0; i < getNest(); i++) {
            std::cout << "  ";
        }
        std::cout << "[S]: R - " << getRes() << " Ohms, V - " << getVolt() 
                  << " Volts, I - " << getCurr() << " Amps\n"; 
        for (size_t i = 0; i < sequence.getCount(); i++) { 
            sequence[i] -> print(out);
        }
        return out;
    };

};

#endif
