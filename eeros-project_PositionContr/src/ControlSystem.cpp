#include "ControlSystem.hpp"

ControlSystem::ControlSystem(double dt)
    : E1("enc1"),
      E2("enc2"), 
      kp((1/dt)/(4.6*0.7)*(1/dt)/(4.6*0.7)),
      kd(2*0.7*(1/dt)/(4.6*0.7)),
      M(3441/104*3441/104*6.8e-8),
      Qmax(0.1),
      invkm(1/8.44e-3),
      invi(104/3441),
      R(8),
      vmax(21.21),
      km(8.44e-3),
      i(3441/104),
      M1("motor1"),
      timedomain("Main time domain", dt, true)
{
    // Name all blocks
    E1.setName("E1");
    E2.setName("E2");
    e.setName("e");
    kp.setName("kp");
    ed.setName("ed");
    kd.setName("kd");
    qdd.setName("qdd");
    M.setName("M");
    Qmax.setName("Qmax");
    invkm.setName("invkm");
    invi.setName("invi");
    R.setName("R");
    qd.setName("qd");
    vmax.setName("vmax");
    km.setName("km");
    i.setName("i");
    U.setName("U");
    M1.setName("M1");

    // Name all signals
    E1.getOut().getSignal().setName("q1 [rad]");
    E2.getOut().getSignal().setName("q2 [rad]");
    e.getOut().getSignal().setName("e [rad]");
    kp.getOut().getSignal().setName("qdd_cp [rad/s^2]");
    ed.getOut().getSignal().setName("ed [rad/s]");
    kd.getOut().getSignal().setName("qdd_cd [rad/s^2]");
    qdd.getOut().getSignal().setName("qdd [rad/s^2]");
    M.getOut().getSignal().setName("Q1 [Nm]");
    Qmax.getOut().getSignal().setName("Q1 [Nm]");
    invkm.getOut().getSignal().setName("I1 [A]");
    invi.getOut().getSignal().setName("T1 [Nm]");
    R.getOut().getSignal().setName("U1 [V]");
    qd.getOut().getSignal().setName("qd [rad/s]");
    vmax.getOut().getSignal().setName("qd [rad/s]");
    km.getOut().getSignal().setName("Uom");
    i.getOut().getSignal().setName("om1");
    U.getOut().getSignal().setName("U");

    // Connect signals
    e.getIn(0).connect(E1.getOut());
    e.getIn(1).connect(E2.getOut());
    kp.getIn().connect(e.getOut());
    ed.getIn().connect(e.getOut());
    kd.getIn().connect(ed.getOut());
    qdd.getIn(0).connect(kp.getOut());
    qdd.getIn(1).connect(kd.getOut());
    M.getIn().connect(qdd.getOut());
    Qmax.getIn().connect(M.getOut());
    invkm.getIn().connect(Qmax.getOut());
    invi.getIn().connect(invkm.getOut());
    R.getIn().connect(invi.getOut());
    qd.getIn().connect(E1.getOut());
    vmax.getIn().connect(qd.getOut());
    km.getIn().connect(vmax.getOut());
    i.getIn().connect(km.getOut());
    U.getIn(0).connect(R.getOut());
    U.getIn(1).connect(i.getOut());
    M1.getIn().connect(U.getOut());

    // Add blocks to timedomain
    timedomain.addBlock(E1);
    timedomain.addBlock(E2);
    timedomain.addBlock(e);
    timedomain.addBlock(kp);
    timedomain.addBlock(ed);
    timedomain.addBlock(kd);
    timedomain.addBlock(qdd);
    timedomain.addBlock(M);
    timedomain.addBlock(Qmax);
    timedomain.addBlock(invkm);
    timedomain.addBlock(invi);
    timedomain.addBlock(R);
    timedomain.addBlock(qd);
    timedomain.addBlock(vmax);
    timedomain.addBlock(km);
    timedomain.addBlock(i);
    timedomain.addBlock(U);
    timedomain.addBlock(M1);

    // Add timedomain to executor
    eeros::Executor::instance().add(timedomain);
}