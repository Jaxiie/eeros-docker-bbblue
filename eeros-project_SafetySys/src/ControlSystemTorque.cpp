#include "ControlSystemTorque.hpp"

ControlSystemTorque::ControlSystemTorque(double dt)
    : E2("enc2"), M2scale(0.3/(2*M_PI)), tMax(0.1), km(8/8.44e-3), i(1/(3441/104)), M1("motor1"),
      timedomain("Main time domain", dt, true)
{
    // Name all blocks
    E2.setName("E2");
    M2scale.setName("M2scale");
    tMax.setName("tMax");
    km.setName("km");
    i.setName("i");
    M1.setName("M1");

    // Name all signals
    E2.getOut().getSignal().setName("e2 [rad]");
    M2scale.getOut().getSignal().setName("Tout [Nm]");
    tMax.getOut().getSignal().setName("Tout [Nm]");
    km.getOut().getSignal().setName("Tmot [Nm]");
    i.getOut().getSignal().setName("u1 [V]");

    // Connect signals
    M2scale.getIn().connect(E2.getOut());
    tMax.getIn().connect(M2scale.getOut());
    km.getIn().connect(tMax.getOut());
    i.getIn().connect(km.getOut());
    M1.getIn().connect(i.getOut());

    // Add blocks to timedomain
    timedomain.addBlock(E2);
    timedomain.addBlock(M2scale);
    timedomain.addBlock(tMax);
    timedomain.addBlock(km);
    timedomain.addBlock(i);
    timedomain.addBlock(M1);

    // Add timedomain to executor
    eeros::Executor::instance().add(timedomain);
}