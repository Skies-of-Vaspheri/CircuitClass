#ifndef Circuit_H_INC
#define Circuit_H_INC

#include <iostream>
#include <string>

class Circuit {
    //equivalent resistance, voltage, and current
    double eqRes, voltage, current;
    //How many layers deep is this element into the circuit?
    unsigned short nestLevel;
    //Whats outside just this level?
    Circuit * shell = nullptr;

public:
    //Default constructor
    Circuit(): eqRes(1), voltage(1), current(1), nestLevel(0) {}

    
    //Constructor Resistance
    Circuit(double r): eqRes(1), voltage(1), current(1), 
        nestLevel(0) {
        eqRes = r;
        current = voltage/eqRes;
    }
    

    //Constructor - both variables input
    Circuit(double r, double v): eqRes(1), voltage(1), current(1), 
        nestLevel(0) {
        eqRes = r;
        voltage = v;
        current = voltage/eqRes;
    }

    //Copy Constructor
    Circuit(Circuit& other): eqRes(1), voltage(1), current(1), 
        nestLevel(0) {
        eqRes = (other.getRes());
        voltage = (other.getVolt());
    }

    //Equivalent Resistance get/set functions
    double getRes(void) const {
        return eqRes;
    }
    void setRes(double r, bool update = true) {
        eqRes = r;
        if (update) {
            refreshCircuit();
        }
        return;
    }

    //Voltage get/set functions
    double getVolt(void) const{
        return voltage;
    }
    void setVolt(double v, bool update = true) {
        voltage = v;
        if (update) {
            refreshCircuit();
        }
        return;
    }
    //Current get/set functions
    double getCurr(void) const{
        return current;
    }
    void setCurr(double c, bool update = true) {
        current = c;
        if (update) {
            refreshCircuit();
        }
        return;
    }

    //Nest methods
    size_t getNest(void) const {
        return nestLevel;
    }
    virtual void nest() {
        nestLevel++;
        return;
    }
    //Used to store container pointer info
    void setShell(Circuit * p) {
        shell = p;
    }
    Circuit* getShell(void) {
        return shell;
    }

    
    //Equivalence override
    Circuit& operator=(Circuit& other) {
        setRes(other.getRes());
        setVolt(other.getVolt());
        return *this;
    }
    virtual void operator+=(Circuit* newTerm) {
        newTerm = newTerm;
        return;
    };

    //Destructor
    virtual ~Circuit() = default;

    //Updates all values based on outermost voltage and resistances
    void refreshCircuit() {
        //Get to outermost layer to perform changes
        Circuit * superCircuit = this;
        while (superCircuit -> getShell() != nullptr) {
            superCircuit = superCircuit -> getShell();
        }
        superCircuit -> updateResistance();
        superCircuit -> updateVC();
        return;
    }

    //Override outermost resistance
    void refreshCircuit(double newVolt) {
        //Get to outermost layer to perform changes

        Circuit * superCircuit;
        while (superCircuit -> getShell() != nullptr) {
            superCircuit = superCircuit -> getShell();
        }

        superCircuit -> updateResistance();
        superCircuit -> setVolt(newVolt, false);
        superCircuit -> updateVC();
        return;
    }

    //Update Resistances (dependent on smallest level of nesting)
    virtual double updateResistance() {
        return eqRes;
    }
    //Update volt and current (dependent on outermost nesting)
    virtual void updateVC() {
        setCurr(getVolt()/getRes(), false);
        return;
    }

    //Print method
    virtual std::ostream& print(std::ostream& out) {
        for (size_t i = 0; i < nestLevel; i++) {
            std::cout << "  ";
        }
            std::cout << "R - " << getRes() << " Ohms, V - " << getVolt() 
                  << " Volts, I - " << getCurr() << " Amps\n"; 
        return out;
    };

};

#endif
