#ifndef MyRobotSAFETYPROPERTIES_HPP_
#define MyRobotSAFETYPROPERTIES_HPP_

#include <eeros/safety/SafetyProperties.hpp>
#include <eeros/hal/HAL.hpp>
#include "ControlSystem.hpp"
// #include "ControlSystemTorque.hpp"

class MyRobotSafetyProperties : public eeros::safety::SafetyProperties
{
public:
    MyRobotSafetyProperties(ControlSystem &cs, double dt);

    // Define all possible events
    eeros::safety::SafetyEvent doPowerOn;
    eeros::safety::SafetyEvent systemOff;
    eeros::safety::SafetyEvent systemOn;
    eeros::safety::SafetyEvent powerOff;
    eeros::safety::SafetyEvent emergencyOver;
    eeros::safety::SafetyEvent emergency;
    eeros::safety::SafetyEvent doMotorOn;
    eeros::safety::SafetyEvent doParking;
    eeros::safety::SafetyEvent startDriving;
    eeros::safety::SafetyEvent releaseParking;
    eeros::safety::SafetyEvent systemHalted;
    eeros::safety::SafetyEvent stopDriving;


    // Defina all possible levels
    eeros::safety::SafetyLevel slSystemOff;
    eeros::safety::SafetyLevel slSwitchingOff;
    eeros::safety::SafetyLevel slSwitchingOn;
    eeros::safety::SafetyLevel slEmergency;
    eeros::safety::SafetyLevel slSystemOn;
    eeros::safety::SafetyLevel slMotorPowerOn;
    eeros::safety::SafetyLevel slParking;
    eeros::safety::SafetyLevel slBreaking;
    eeros::safety::SafetyLevel slDriving;


private:
    // Define all critical outputs
    // eeros::hal::Output<bool>* ...;
    eeros::hal::Output<bool>* greenLED;
    eeros::hal::Output<bool>* redLED;

    // Define all critical inputs
    // eeros::hal::Input<bool>* ...;
    eeros::hal::Input<bool>* buttonPause;
    eeros::hal::Input<bool>* buttonMode;

    ControlSystem &cs;
};

#endif // MyRobotSAFETYPROPERTIES_HPP_
