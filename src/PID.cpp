#include "PID.h"

PIDController::PIDController()
    : Kp(0.0f), Ki(0.0f), Kd(0.0f),
      tau(0.0f),
      limMin(0.0f), limMax(0.0f),
      limMinInt(0.0f), limMaxInt(0.0f),
      T(0.0f),
      out(0.0f),
      integrator(0.0f),
      prevError(0.0f),
      differentiator(0.0f),
      prevMeasurement(0.0f)
{
}

void PIDController::init()
{
    integrator = 0.0f;
    prevError = 0.0f;

    differentiator = 0.0f;
    prevMeasurement = 0.0f;

    out = 0.0f;
}

float PIDController::update(float setpoint, float measurement)
{
    float error = setpoint - measurement;
    float proportional = Kp * error;

    integrator += 0.5f * Ki * T * (error + prevError);

    if (integrator > limMaxInt) {
        integrator = limMaxInt;
    } else if (integrator < limMinInt) {
        integrator = limMinInt;
    }

    differentiator = 
        - (2.0f * Kd * (measurement - prevMeasurement)
        + (2.0f * tau - T) * differentiator)
        / (2.0f * tau + T);

    out = proportional + integrator + differentiator;

    if (out > limMax) {
        out = limMax;
    } else if (out < limMin) {
        out = limMin;
    }

    prevError = error;
    prevMeasurement = measurement;

    return out;
}
