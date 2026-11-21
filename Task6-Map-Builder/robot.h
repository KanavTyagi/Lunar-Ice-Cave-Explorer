#pragma once
/*
 - Basic robot structure 
 - globally needed arrays
 - function declaration
*/

struct robot
{
	int x; 
	int y;
	int curr_dir;	/* Current direction N, S, E, W */

	/* Restore things if overshoot */
	int oldx;
	int oldy;
	int old_dir;
};

typedef struct robot ROBOT;
ROBOT mylice;

extern int state;

// defined here so it can be read globally 
enum direction { NORTH, SOUTH, EAST, WEST, IDLE };

extern void robot_init();
extern void robot_move(char);
extern void move_cursor(char direction);
extern void move_to_home(void);
extern void go_robot_go();

