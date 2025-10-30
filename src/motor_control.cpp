#include "ros/ros.h"
#include "geometry_msgs/Twist.h"
#include <math.h>

// ======================================================
// SAFETY STUBS for running without WiringPi (simulation)
// ======================================================
#ifdef __arm__
  #include <wiringPi.h>
  #include <softPwm.h>
#else
  // --- Fake GPIO constants and functions ---
  #define OUTPUT 1
  #define HIGH 1
  #define LOW 0

  inline void wiringPiSetup() { ROS_INFO("[SIM] wiringPiSetup()"); }
  inline void pinMode(int pin, int mode) { ROS_INFO("[SIM] pinMode(%d,%d)", pin, mode); }
  inline void digitalWrite(int pin, int val) { ROS_INFO("[SIM] digitalWrite(%d,%d)", pin, val); }
  inline int softPwmCreate(int pin, int start, int range) { ROS_INFO("[SIM] softPwmCreate(%d,%d,%d)", pin, start, range); return 0; }
  inline void softPwmWrite(int pin, int val) { ROS_INFO("[SIM] softPwmWrite(%d,%d)", pin, val); }
#endif
// ======================================================



#define M1 28
#define M2 29
#define M3 22
#define M4 23
#define PWMB 25
#define PWMA 26
 
 
void Motorpin() //setup do controlo do motor
{
	wiringPiSetup ();
	pinMode(M1 , OUTPUT );
	pinMode(M2 , OUTPUT );
	pinMode(M3 , OUTPUT );
	pinMode(M4 , OUTPUT );
	softPwmCreate(PWMA , 0, 100);
	softPwmCreate(PWMB , 0, 100);
}

void MotorControls(const geometry_msgs::Twist::ConstPtr& msg)
{
	//Left motor	
	int forwardSpeedLeft(25) ;
   	int backwardSpeedLeft (25);

   	// Right  Motor
   	int forwardSpeedRight(25) ;
   	int backwardSpeedRight(25) ;
	//ROS_INFO("linear.x %f", msg->linear.x);
	//ROS_INFO("angular.z %f", msg->angular.z);

   	if(msg ->linear.x > 0 )//frente
  	{
		
		if((msg->angular.z>0.15) && (msg->angular.z<2.4)){//frente esquerda u
			digitalWrite(M1, LOW);
			digitalWrite(M2, HIGH);
			digitalWrite(M3, LOW);
			digitalWrite(M4, HIGH);
			softPwmWrite(PWMA , sin(msg->angular.z)*(forwardSpeedRight*(msg ->linear.x)));
			softPwmWrite(PWMB , cos(msg->angular.z)*(forwardSpeedLeft*(msg ->linear.x)));
			
			
		}
		else if((msg->angular.z<-0.15) && (msg->angular.z>-2.4)){//frente direita o
			digitalWrite(M1, LOW);
			digitalWrite(M2, HIGH);
			digitalWrite(M3, LOW);
			digitalWrite(M4, HIGH);
			softPwmWrite(PWMA , cos(-msg->angular.z)*(forwardSpeedRight*(msg ->linear.x)));
			softPwmWrite(PWMB ,sin(-msg->angular.z)*(forwardSpeedLeft*(msg ->linear.x)));
						
			
		}

		else{
			digitalWrite(M1, LOW);
			digitalWrite(M2, HIGH);
			digitalWrite(M3, LOW);
			digitalWrite(M4, HIGH);
			softPwmWrite(PWMA , forwardSpeedRight*msg ->linear.x);
       		softPwmWrite(PWMB , forwardSpeedLeft*msg ->linear.x);
		}
    	}
    	  
	if(msg ->linear.x < 0)//tras
    	{
    	
		if(msg->angular.z==0){//tras ,
			digitalWrite(M1, HIGH);
			digitalWrite(M2, LOW); 
			digitalWrite(M3, HIGH);
			digitalWrite(M4, LOW);
			softPwmWrite(PWMA , backwardSpeedRight*(-msg ->linear.x));
			softPwmWrite(PWMB , backwardSpeedLeft*(-msg ->linear.x));

			//ROS_INFO("Tras");
		}
		else if(msg->angular.z>0){//tras esquerda .
			digitalWrite(M1, HIGH);
			digitalWrite(M2, LOW); 
			digitalWrite(M3, HIGH);
			digitalWrite(M4, LOW);
			softPwmWrite(PWMA ,  cos(msg->angular.z)*(backwardSpeedRight*(-msg ->linear.x)));
			softPwmWrite(PWMB , sin(msg->angular.z)*(backwardSpeedLeft*(-msg ->linear.x)));
			// softPwmWrite(PWMB , msg->angular.z*10*(-msg ->linear.x));
			
		

		}
		else if(msg->angular.z<0){//frente direita m
			digitalWrite(M1, HIGH);
			digitalWrite(M2, LOW); 
			digitalWrite(M3, HIGH);
			digitalWrite(M4, LOW);
			softPwmWrite(PWMA , sin(-msg->angular.z)*(backwardSpeedRight*(-msg ->linear.x)));
			softPwmWrite(PWMB ,  cos(-msg->angular.z)*(backwardSpeedLeft*(-msg ->linear.x)));
			
			// softPwmWrite(PWMA , (-msg->angular.z)*10*(-msg ->linear.x));
			// softPwmWrite(PWMB ,  (-msg->angular.z)*backwardSpeedRight*(-msg ->linear.x));
			
		}
	}
	if ( msg ->linear.x == 0){ 
		if (msg ->angular.z == 0)//parar k
    		{
			digitalWrite(M1, LOW);
			digitalWrite(M2, LOW);
			digitalWrite(M3, LOW);
			digitalWrite(M4, LOW);
			softPwmWrite(PWMA , 0);
			softPwmWrite(PWMB , 0);

	
   		}
		else if (msg ->angular.z > 0)//esquerda j
    		{
			digitalWrite(M1, HIGH);
			digitalWrite(M2, LOW);
			digitalWrite(M3, LOW);
			digitalWrite(M4, HIGH);
			softPwmWrite(PWMA , forwardSpeedRight*msg ->angular.z);
			softPwmWrite(PWMB , backwardSpeedLeft*msg ->angular.z);

			

		}

		else if (msg ->angular.z< 0)//direita l
    		{

			digitalWrite(M1, LOW);
			digitalWrite(M2, HIGH);
			digitalWrite(M3, HIGH);
			digitalWrite(M4, LOW);
			softPwmWrite(PWMA , backwardSpeedRight*(-msg ->angular.z));
			softPwmWrite(PWMB , forwardSpeedLeft*(-msg ->angular.z));
       			
		}
	}

	// int SpeedupLeft (5);
	// int SpeedbackLeft (3);
	
	// int SpeedupRight (5);
	// int SpeedbackRight (3);

	// if ( msg->linear.x == 0.5 && msg->angular.z == 0) //move forward
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, HIGH);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, HIGH);
	// 	softPwmWrite(PWMA , SpeedupLeft);
	// 	softPwmWrite(PWMB , SpeedupRight);
	// }
	// else if ( msg->linear.x == -0.5 && msg->angular.z == 0) //move backwards
	// {
	// 	digitalWrite(M1, HIGH);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, HIGH);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , SpeedbackLeft);
	// 	softPwmWrite(PWMB , SpeedbackRight);
	// }
	// else if ( msg->linear.x == 0 && msg->angular.z == 0) //stop
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , 0);
	// 	softPwmWrite(PWMB , 0);
	// }
	// else if ( msg->linear.x == 0.5 && msg->angular.z == 1) //move up left
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, HIGH);
	// 	softPwmWrite(PWMA , SpeedupLeft);
	// 	softPwmWrite(PWMB , 1);
	// }
	// else if ( msg->linear.x == 0.5 && msg->angular.z == -1) //move up right
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, HIGH);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , 1);
	// 	softPwmWrite(PWMB , SpeedupRight);
	// }
	// else if ( msg->linear.x == -0.5 && msg->angular.z == -1) //move back left
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, HIGH);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , SpeedbackRight);
	// 	softPwmWrite(PWMB , 1);
	// }
	// else if ( msg->linear.x == -0.5 && msg->angular.z == 1) //move back right
	// {
	// 	digitalWrite(M1, HIGH);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , 1);
	// 	softPwmWrite(PWMB , SpeedbackLeft);
	// }
	// else if ( msg->linear.x == 0 && msg->angular.z == 1) //move left
	// {	digitalWrite(M1, HIGH);
	// 	digitalWrite(M2, LOW);
	// 	digitalWrite(M3, LOW);
	// 	digitalWrite(M4, HIGH);	
	// 	softPwmWrite(PWMA , SpeedbackLeft);
	// 	softPwmWrite(PWMB , SpeedupRight);
	// }
	// else if ( msg->linear.x == 0 && msg->angular.z == -1 ) //move right
	// {
	// 	digitalWrite(M1, LOW);
	// 	digitalWrite(M2, HIGH);
	// 	digitalWrite(M3, HIGH);
	// 	digitalWrite(M4, LOW);
	// 	softPwmWrite(PWMA , SpeedupLeft);
	// 	softPwmWrite(PWMB , SpeedbackRight);
	// }
}

int main(int argc, char **argv)
{
	
	ros::init(argc, argv, "motores");

	ros::NodeHandle node;
	Motorpin();
	ros::Subscriber sub = node.subscribe("/cmd_vel",1,MotorControls);

	ros::spin();

	return 0;
	
}