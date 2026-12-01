/*
 * pid.c
 *
 * Discrete PID controller with output limits, anti-windup and
 * proportional-on-error / proportional-on-measurement modes.
 */

#include "pid.h"






void compute(PID_HandleTypeDef* hpid)
{

	  if(!hpid->inAuto) return;

	  unsigned long now = HAL_GetTick();
	  double timeChange = (double)(now - hpid->lastTime);

	  if(timeChange >= hpid->sampleTime)
	  {

		  double error = hpid->Setpoint - hpid->Input;
		  double dInput = (hpid->Input - hpid->lastInput);
		  hpid->outputSum += (hpid->ki * error);

		  if(!hpid->pOnE){//Proportional on Measurement

		  hpid->outputSum-= hpid->kp * dInput;
		  if(hpid->outputSum > hpid->outMax) hpid->outputSum = hpid->outMax;
		  else if(hpid->outputSum < hpid->outMin) hpid->outputSum = hpid->outMin;
		  }

		  else if(hpid->pOnE){//Proportional on Error

		  hpid->Output = hpid->kp * error;
		  if(hpid->outputSum > hpid->outMax) hpid->outputSum = hpid->outMax;	//limit ITerm
		  else if(hpid->outputSum < hpid->outMin) hpid->outputSum = hpid->outMin;
		  }

		  else hpid->Output = 0;

		  hpid->Output += hpid->outputSum - hpid->kd * dInput;

		  if(hpid->Output > hpid->outMax) hpid->Output = hpid->outMax;
		  else if(hpid->Output < hpid->outMin) hpid->Output = hpid->outMin;

		  hpid->lastInput = hpid->Input;
		  hpid->lastTime = now;

	  }
}


void setTunings(PID_HandleTypeDef* hpid, double Kp, double Ki, double Kd, int p0n)
{
	if(Kp < 0 || Ki < 0 || Kd < 0) return;

	hpid->pOnE = p0n == P_ON_E;

	double sampleTimeInSec = (double)hpid->sampleTime / 1000;
	hpid->kp = Kp;
	hpid->ki = Ki * sampleTimeInSec;
	hpid->kd = Kd/ sampleTimeInSec;

	if(hpid->controllerDirection == REVERSE)
	{
		hpid->kp = (0 - hpid->kp);
		hpid->ki = (0 - hpid->ki);
		hpid->kd = (0 - hpid->kd);
	}
}

void setSampleTime(PID_HandleTypeDef* hpid, uint16_t newSampleTime)
{

	if(newSampleTime == 0) return;

	if(hpid->sampleTime > 0)	/* rescale gains only if a sample time was already set */
	{
		double ratio = (double)newSampleTime / (double)hpid->sampleTime;

		hpid->ki *= ratio;
		hpid->kd /= ratio;
	}
	hpid->sampleTime = newSampleTime;

}

void setOutputLimits(PID_HandleTypeDef* hpid, double Min, double Max)
{

	if(Min > Max) return;
	hpid->outMin = Min;
	hpid->outMax = Max;

	if(hpid->Output > hpid->outMax) hpid->Output = hpid->outMax;
	else if(hpid->Output < hpid->outMin) hpid->Output = hpid->outMin;

	if(hpid->outputSum > hpid->outMax) hpid->outputSum = hpid->outMax;
	else if(hpid->outputSum < hpid->outMin) hpid->outputSum = hpid->outMin;



}

void setMode(PID_HandleTypeDef* hpid, int Mode)
{
	bool newAuto = (Mode == AUTOMATIC);
	if(newAuto && !hpid->inAuto)
	{
		Initialize(hpid);
	}
	hpid->inAuto = newAuto;
}

void Initialize(PID_HandleTypeDef* hpid)
{
	hpid->lastInput = hpid->Input;
	hpid->outputSum = hpid->Output;
	if(hpid->outputSum > hpid->outMax) hpid->outputSum = hpid->outMax;
	else if(hpid->outputSum < hpid->outMin) hpid->outputSum = hpid->outMin;
}

void setControllerDirection(PID_HandleTypeDef* hpid, int direction)
{
	hpid->controllerDirection = direction;
}

void execute(PID_HandleTypeDef* hpid)
{
	if(hpid->inAuto)
		__HAL_TIM_SET_COMPARE(hpid->htimactuator, hpid->TIM_CHANNEL_ACTUATOR, hpid->Output);
}

