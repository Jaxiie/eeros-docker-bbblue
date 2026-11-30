#include "ControlSystem.hpp"

ControlSystem::ControlSystem(double dt)
    : E2("enc2"), M2scale(21.2057/(2*M_PI)), mLimit(21.21), km(8.44e-3), i(3441/104), M1("motor1"),
      timedomain("Main time domain", dt, true)
{
    // Name all blocks
    E2.setName("E2");
    M2scale.setName("M2scale");
    mLimit.setName("mLimit");
    km.setName("km");
    i.setName("i");
    M1.setName("M1");

    // Name all signals
    E2.getOut().getSignal().setName("e2 [rad]");
    M2scale.getOut().getSignal().setName("qd1 [rad/s]");
    mLimit.getOut().getSignal().setName("qd1 [rad/s]");
    km.getOut().getSignal().setName("om1 [rad/s]");
    i.getOut().getSignal().setName("u1 [V]");

    // Connect signals
    M2scale.getIn().connect(E2.getOut());
    mLimit.getIn().connect(M2scale.getOut());
    km.getIn().connect(mLimit.getOut());
    i.getIn().connect(km.getOut());
    M1.getIn().connect(i.getOut());

    // Add blocks to timedomain
    timedomain.addBlock(E2);
    timedomain.addBlock(M2scale);
    timedomain.addBlock(mLimit);
    timedomain.addBlock(km);
    timedomain.addBlock(i);
    timedomain.addBlock(M1);

    // Add timedomain to executor
    eeros::Executor::instance().add(timedomain);
}