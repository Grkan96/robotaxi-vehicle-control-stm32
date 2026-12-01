/*
 * pid.h
 *
 * Discrete PID controller with output limits, anti-windup and
 * proportional-on-error / proportional-on-measurement modes.
 */

#ifndef INC_PID_H_
#define INC_PID_H_

#include "main.h"
#include "stdbool.h"


#define MANUAL 0
#define AUTOMATIC 1

#define DIRECT 0
#define REVERSE 1



#define P_ON_M 0
#define P_ON_E 1

typedef struct PID_HandleTypeDef
{

	TIM_HandleTypeDef* htimsens;
	TIM_HandleTypeDef* htimactuator;
	unsigned long lastTime;
	double Input, Output, Setpoint;
	double errSum, lastErr;
	double lastInput;
	double kp, ki, kd;
	uint16_t TIM_CHANNEL_ACTUATOR;
	uint16_t sampleTime;
	int16_t outMax;
	int16_t outMin;
	bool inAuto;
	int controllerDirection;
	bool pOnE;
	double outputSum;


} PID_HandleTypeDef;


void compute(PID_HandleTypeDef* hpid);

void setTunings(PID_HandleTypeDef* hpid, double Kp, double Ki, double Kd, int p0n);

void setSampleTime(PID_HandleTypeDef* hpid, uint16_t newSampleTime);

void setOutputLimits(PID_HandleTypeDef* hpid, double Min, double Max);

void setMode(PID_HandleTypeDef* hpid, int Mode);

void Initialize(PID_HandleTypeDef* hpid);

void setControllerDirection(PID_HandleTypeDef* hpid, int direction);

void execute(PID_HandleTypeDef* hpid);

#endif /* INC_PID_H_ */
