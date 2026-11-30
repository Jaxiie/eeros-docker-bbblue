#ifndef CONTROLSYSTEMTORQUE_HPP_
#define CONTROLSYSTEMTORQUE_HPP_

#include <eeros/control/TimeDomain.hpp>
#include <eeros/core/Executor.hpp>
#include <eeros/control/PeripheralInput.hpp>
#include <eeros/control/Gain.hpp>
#include <eeros/control/Saturation.hpp>
#include <eeros/control/Constant.hpp>
#include <eeros/control/PeripheralOutput.hpp>


using namespace eeros::control;

class ControlSystemTorque
{
public:
    ControlSystemTorque(double dt);

    // Define Blocks
    PeripheralInput<> E2;
    Gain<> M2scale;
    Saturation<> tMax;
    Gain<> km;
    Gain<> i;
    PeripheralOutput<> M1;

    TimeDomain timedomain;
};

#endif // CONTROLSYSTEMTORQUE_HPP