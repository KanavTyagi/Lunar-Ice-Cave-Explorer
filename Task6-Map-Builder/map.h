/* 
Contains the Map Cell Structure
	- deffault values and global variable
	- Extern function declaration
*/

#pragma once

#include "stdio.h"
#include "malloc.h"

#define LATS	100 // Max number of the lattitudes 
#define LONS	100 // Max number of the Longitudes  

#define FALSE	0 // To mark false when we return 0 from a function
#define TRUE	1 // To mark True when we return 1 from a function


#define OFFSET 50 // the offset helps convert lattitude and lonitude to the index value 
#define START_POSITION 0 // Start point of the file 


// The following are the deffault values of the 
// Various attributes of the cell as noted in the document 
#define FRICTION 5 
#define RADIATION 0
#define RITTERBARIUM 0
#define ICE_PERCANTAGE 0 


#define LAYERS 100


// Globals to help us keep track of our position adn the previous position
extern int cur_y;
extern int cur_x;
extern int prev_x;
extern int prev_y;


// the 
struct cell
{
	int Cur_record; // The position of the cell in the file can be reached through here
	int path_explored; // This attribute will be used in task 7
	int Next_record; // The next record to help us make the List
	short level; // the current layer of the cell
	short CUP_y; // stores CUP row number
	short CUP_x; // stores CUP column number
	char symb; // Symb saved at the position
	short x_coord; // stores the coordinates (wrt start (0,,0)) column number
	short y_coord; // stores the coordinates (wrt start (0,,0)) row number
	short explored; // Flag to check if we have visted the cell or not 

	// The requred attributes of the Cell
	short Fri; 
	short Radi;
	short Ritter;
	short Ice_Perc;
	char soil_type; // Can be P for Powdery, R for Rocky , W for ICE

	// To mark the Portals 
	short Bgcolor;
};

typedef struct cell CELL;



/* A map has layers (5) of longitudes and latitudes */
//CELL*** array[LAYERS]; // Array for layers

extern void initialize_map();
extern int convert_current_to_index(int current_position);
extern void save_character_and_position(char symbol, int x, int y);
extern void print_character(void);
extern int check_within_map_bounds(void);
extern void shift_screen(char ch);
extern void delete_cell(void);
extern void delete_file_operations(int current, int next_cell_record);
extern void shift_cell_in_file(char cha);