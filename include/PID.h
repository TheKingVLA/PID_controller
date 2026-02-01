#ifndef PID_H
#define PID_H

class PIDController {
public:
    PIDController();

    void init();
    float update(float setpoint, float measurement);

    float Kp;
    float Ki;
    float Kd;

    // Derivative low-pass filter time constant
    float tau;       

    // Output limits
    float limMin;     
    float limMax;

    // Integrator limits
    float limMinInt;  
    float limMaxInt;

    // Sample time (seconds)
    float T;  

    float out;

private:
    float integrator;
    float prevError;
    float differentiator;
    float prevMeasurement;
};

#endif 