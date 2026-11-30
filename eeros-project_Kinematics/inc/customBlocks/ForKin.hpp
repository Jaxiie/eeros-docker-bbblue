#ifndef FORKIN_HPP_
#define FORKIN_HPP_

#include <eeros/control/Blockio.hpp>
#include <eeros/math/Matrix.hpp>
#include <eeros/control/Blockio.hpp>
#include <eeros/control/InputSub.hpp>
// Include header files for the subblocks

using namespace eeros::control;
using namespace eeros::math;

template <typename T = double>
class ForKin : public Blockio<1,1,T>   // Set the number of inputs and outputs
{
public:
    ForKin(double B, Vector2 GrRInit = 0.0, double phiInit = 0.0) :
        B(B),
        vw(this),
        // Lambda function of Block RJW
        RJW([&, B]() 
        {
            Matrix<3,2> M = {0.5, 0.0, -1.0/B, 0.5, 0.0, 1.0/B};
            Vector3 out = M*RJW.getIn().getSignal().getValue();
        
        for (int i = 0; i < 3; i++)
        {
            RJW.getOut(i).getSignal().setValue(out(i));
            RJW.getOut(i).getSignal().setTimestamp(RJW.getIn().getSignal().getTimestamp());
        } }),


    {
        // Connect subblocks, initialize variables, ...
    }

    // Implement getter functions for the subsystem inputs

    virtual void run()
    {
        // Calculate output values, set timestamps and 
        // call the run method of the subblocks
    }

protected:
    // Define intermediate variables and subblocks
};

#endif //FORKIN_HPP_
