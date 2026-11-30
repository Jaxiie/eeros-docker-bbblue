#include "MyRobotSafetyProperties.hpp"

MyRobotSafetyProperties::MyRobotSafetyProperties(ControlSystem &cs, double dt)
    : cs(cs),
    
      slSystemOff("System is offline"),
      slSwitchingOff("System switching off"),
      slSwitchingOn("System switching on"),
      slEmergency("Emergency occured"),
      slSystemOn("System is online"),
      slMotorPowerOn("Power at the Motors"),
      slParking("Parking applied"),
      slBreaking("Motor breaking active"),
      slDriving("System driving"),

      doPowerOn("Start up the System"),
      systemOff("Switching System off"),
      systemOn("Switching System on"),
      powerOff("Shut down the System"),
      emergencyOver("Reset emergency"),
      emergency("Emergency detected"),
      doMotorOn("Apply power to Motor"),
      doParking("Setup parking break"),
      startDriving("Drive the Motors"),
      releaseParking("Relese parking break"),
      systemHalted("Get in ready state"),
      stopDriving("Slow system down")

{  
    eeros::hal::HAL &hal = eeros::hal::HAL::instance();

    // Declare and add critical outputs
    // ... = hal.getLogicOutput("...");
    greenLED = hal.getLogicOutput("onBoardLEDgreen");
    redLED = hal.getLogicOutput("onBoardLEDred");
    // criticalOutputs = { ... };
    criticalOutputs = {greenLED,redLED};
    // Declare and add critical inputs
    // ... = eeros::hal::HAL::instance().getLogicInput("...", ...);
    buttonPause = eeros::hal::HAL::instance().getLogicInput("onBoardButtonPause");
    buttonMode = eeros::hal::HAL::instance().getLogicInput("onBoardButtonMode");
    // criticalInputs = { ... };
    criticalInputs = {buttonPause,buttonPause};
    // Add all safety levels to the safety system
    addLevel(slSystemOff);
    addLevel(slSwitchingOff);
    addLevel(slSwitchingOn);
    addLevel(slEmergency);
    addLevel(slSystemOn);
    addLevel(slMotorPowerOn);
    addLevel(slParking);
    addLevel(slBreaking);
    addLevel(slDriving);

    // Add events to individual safety levels
    slSystemOff.addEvent(doPowerOn, slSwitchingOn, kPublicEvent);
    slSwitchingOff.addEvent(systemOff, slSystemOff, kPrivateEvent);
    slSwitchingOn.addEvent(systemOn, slSystemOn, kPrivateEvent);
    slEmergency.addEvent(emergencyOver, slSystemOn, kPublicEvent);
    slSystemOn.addEvent(doMotorOn, slMotorPowerOn, kPrivateEvent);
    slMotorPowerOn.addEvent(doParking, slParking, kPrivateEvent);
    slMotorPowerOn.addEvent(startDriving, slDriving, kPrivateEvent);
    slParking.addEvent(startDriving, slDriving, kPrivateEvent);
    slParking.addEvent(releaseParking, slMotorPowerOn, kPrivateEvent);
    slBreaking.addEvent(systemHalted, slMotorPowerOn, kPublicEvent);
    slDriving.addEvent(powerOff, slBreaking, kPrivateEvent);
    slDriving.addEvent(emergency, slBreaking, kPrivateEvent);
    slDriving.addEvent(stopDriving, slBreaking, kPrivateEvent);

    // Add events to multiple safety levels
    // addEventToAllLevelsBetween(lowerLevel, upperLevel, event, targetLevel, kPublicEvent/kPrivateEvent);
    addEventToAllLevelsBetween(slEmergency, slParking, powerOff, slSwitchingOff, kPublicEvent);
    addEventToAllLevelsBetween(slSystemOn, slBreaking, emergency, slEmergency, kPublicEvent);
    // Define input actions for all levels
    // level.setInputActions({ ... });
    slSystemOff.setInputActions({ignore(buttonPause), ignore(buttonMode)});
    slSwitchingOff.setInputActions({ignore(buttonPause), ignore(buttonMode)});
    slSwitchingOn.setInputActions({ignore(buttonPause), ignore(buttonMode)});
    slEmergency.setInputActions({ignore(buttonPause), check(buttonMode,false,emergencyOver)});
    slSystemOn.setInputActions({check(buttonPause,false,emergency), ignore(buttonMode)});
    slMotorPowerOn.setInputActions({check(buttonPause,false,emergency), ignore(buttonMode)});
    slParking.setInputActions({check(buttonPause,false,emergency), ignore(buttonMode)});
    slBreaking.setInputActions({check(buttonPause,false,emergency), ignore(buttonMode)});
    slDriving.setInputActions({check(buttonPause,false,emergency), ignore(buttonMode)});
    // Define output actions for all levels
    // level.setOutputActions({ ..0. });
    slSystemOff.setOutputActions({set(greenLED,false), set(redLED,false)});
    slSwitchingOff.setOutputActions({set(greenLED,false), set(redLED,true)});
    slSwitchingOn.setOutputActions({set(greenLED,true), set(redLED,false)});
    slEmergency.setOutputActions({set(greenLED,true), set(redLED,true)});
    slSystemOn.setOutputActions({set(greenLED,true), set(redLED,false)});
    slMotorPowerOn.setOutputActions({set(greenLED,true), set(redLED,false)});
    slParking.setOutputActions({set(greenLED,true), set(redLED,false)});
    slBreaking.setOutputActions({set(greenLED,false), set(redLED,true)});
    slDriving.setOutputActions({set(greenLED,true), set(redLED,false)});
    // Define and add level actions
    slSystemOff.setLevelAction([&](SafetyContext *privateContext) {
        cs.timedomain.stop();
        eeros::Executor::stop();
    });

    slSwitchingOff.setLevelAction([&](SafetyContext *privateContext) {
        privateContext->triggerEvent(systemOff);
    });

    slSwitchingOn.setLevelAction([&](SafetyContext *privateContext) {
        cs.timedomain.start();
        cs.fwKinOdom.enable();
        privateContext->triggerEvent(systemOn);
    
    });

    slEmergency.setLevelAction([&](SafetyContext *privateContext) {
        cs.fwKinOdom.disable();
    });

    slSystemOn.setLevelAction([&](SafetyContext *privateContext) {
        if (slSystemOn.getNofActivations()*dt >= 1)   // wait 1 sec
        {
            cs.fwKinOdom.enable();
            privateContext->triggerEvent(doMotorOn);
        }
    });

    slMotorPowerOn.setLevelAction([&](SafetyContext *privateContext) {
        if (slMotorPowerOn.getNofActivations()*dt >= 8)   // wait 1 sec
        {
            cs.fwKinOdom.enable();
            privateContext->triggerEvent(startDriving);
        }
    });

    slParking.setLevelAction([&](SafetyContext *privateContext) {
        if (slParking.getNofActivations()*dt >= 6)   // wait 1 sec
        {
            privateContext->triggerEvent(startDriving);
        }
    });
    
    slBreaking.setLevelAction([&](SafetyContext *privateContext) {
        if (slBreaking.getNofActivations()*dt >= 2)   // wait 1 sec
        {
            privateContext->triggerEvent(systemHalted);
        }
    });

    slDriving.setLevelAction([&](SafetyContext *privateContext) {
        if (slDriving.getNofActivations()*dt >= 10)   // wait 1 sec
        {
            cs.fwKinOdom.enable();
            privateContext->triggerEvent(stopDriving);
        }
    });

    // Define entry level
    setEntryLevel(slSystemOff);

    // Define exit function
    exitFunction = ([&](SafetyContext *privateContext) {
        privateContext->triggerEvent(powerOff);
    });
}
