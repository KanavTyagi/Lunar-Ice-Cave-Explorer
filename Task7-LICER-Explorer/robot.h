#pragma once
/*
 - Basic robot structure
 - globally needed arrays
 - function declaration
*/


#include <stdbool.h>


#define MOVING_COST 0.05 // This is the battery cost of mving with each move 

#define CRITICAL_BATTERY 0.25 // This is teh battery requred to change the battery and be able to replace it 

#define CANADA_ARM_COST 0.1 // To use the canada aarm junior to view the cell

#define BRIDGECOST 2 // The cost to open the Bridge and the cost to reterive it  
// Creating a sepeartate structure of the licer 

#define MAX_RAD 100.0 // The Max Radiation that the Licer can Handle

#define MAX_BATTERY 150.0 // The max battery level of the battery 

#define LOOP_START 0 // For the for loops

#define ICE_FOUND 100

extern int battery_status;

extern int radiation_status; 

extern int SPEED;

extern int ICE_X;
extern int ICE_Y; 
extern int ICE_LAYER; 



struct payload 
{
	int Batery; 
	int Bridge;
	int Decomposition;
	
};

typedef struct payload PAYLOAD;

struct licer
{
	int x;
	int y;
	float battery;
	float radiation;
	PAYLOAD Payload;
};

typedef struct licer LICER;
struct robot
{
	int x;
	int y;
	int curr_dir;	/* Current direction N, S, E, W */
	/* Restore things if overshoot */
	int oldx;
	int oldy;
	int old_dir;
	float battery;
	float radiation; 
};

typedef struct robot ROBOT;
ROBOT mylice;


LICER Licer; 

extern int state;

// defined here so it can be read globally 
enum direction { NORTH, SOUTH, EAST, WEST, IDLE };

extern void robot_init();

extern void Licer_init(void); 
extern int Licer_move(void); 
extern void licer_penalty(int lon, int lat); 
extern void display_licer_grid(void); 
extern void portable_sleep(unsigned milliseconds); // using to put the licer to sleep 
extern int check_status(void);



