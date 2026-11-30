#ifndef SETMOTORVOLTAGE_HPP_
#define SETMOTORVOLTAGE_HPP_

#include <eeros/sequencer/Step.hpp>
#include "ControlSystem.hpp"

class SetMotorVoltage : public eeros::sequencer::Step
{
public:
    SetMotorVoltage(std::string name, eeros::sequencer::Sequence *caller, ControlSystem &cs)
        : cs(cs), eeros::sequencer::Step(name, caller)
    {
        log.info() << "Step created: " << name;
    }

    int operator() (double motorVoltage)
    {
        // do something
        this->motorVoltage = motorVoltage;
        return start();
    }

    int action()
    {
        cs.motorVoltageSetpoint.setValue(motorVoltage);
        return 0;
    }

private:
    // Define variables, conditions, monitors, exception sequences, ...
    ControlSystem &cs;
    double motorVoltage;
};

#endif // SETMOTORVOLTAGE_HPP_
