#pragma once
/*
 - Define basic screen structures
 - Need row min and max, and col min and max
 - Center needed for starting robot
*/
#define MAX_MAP_ROW 100  // Maximum number of rows in  map
#define MAX_MAP_COL 100  // Maximum number of columns in map
typedef struct scr_coord
{
	int col;
	int row;
}SCR_COORD;

typedef struct screen
{
	SCR_COORD min;
	SCR_COORD max;
	SCR_COORD center;
} SCREEN;

extern SCREEN screen;


/* Entry points for functions */
extern void print_msg(char* msg);
extern void screen_init();

extern void print_stats(void); 



