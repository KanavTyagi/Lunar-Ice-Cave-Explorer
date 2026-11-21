/*
 - Robot
	- robot_init - initialize robot to center of screen and draw starting symbol
	- robot_move - move the robot if possible adn move the cursor when shifting the screen
	- move_cursor - moves the cursor when in cursor mode
	- move_to_home - moves to the center of the screen
*/

#include "VT100.h"
#include "screen.h"
#include "robot.h"
#include "map.h"
#include "layer.h"
#include "file_structure.h"
// removed the need for this can delte here 
#define START_SYM	'*'

// directional array to help determine the current direction
//enum direction { NORTH, SOUTH, EAST, WEST, IDLE };


/* Tunnel symbol to display [new dir][old dir] */
char cell_sym[4][5] = {
	/*	Old: NO  SO  ET  WT  IDL    New:*/
			{VR, VR, LR, LL, VR}, /* NO */
			{VR, VR, UR, UL, VR}, /* SO */
			{UL, LL, HR, HR, HR}, /* ET */
			{UR, LR, HR, HR, HR}  /* WT */
};

// directional array to facilitate movement
short del_y[] = { -1, 1, 0, 0 };
short del_x[] = { 0, 0, 1, -1 };

// directional array for the map
short d_y[] = {1 , -1 , 0 , 0};
short d_x[] = { 0 ,0 , -1 , 1 };



// table to look up for the overlap symbol overlap[newsymbol][oldsymbol]
enum symbol overlap[11][15] = {
/* old     j     k     l     m     n     o     p     q     r     s     t     u     v     w     x	  new*/
		{ 'j' , 'u' , 'n' , 'v' , 'n' ,	' ' , ' ' , 'v' , ' ' , ' ' , 'n' , 'u' , 'v' , 'n' , 'u'}, /* j */
		{ 'u' , 'k' , 'w' , 'n' , 'n' ,	' ' , ' ' , 'w' , ' ' , ' ' , 'n' , 'u' , 'n' , 'w' , 'u'}, /* k */
		{ 'n' , 'w' , 'l' , 't' , 'n' ,	' ' , ' ' , 'w' , ' ' , ' ' , 't' , 'n' , 'n' , 'w' , 't'}, /* l */
		{ 'v' , 'n' , 't' , 'm' , 'n' ,	' ' , ' ' , 'v' , ' ' , ' ' , 't' , 'n' , 'v' , 'n' , 't'}, /* m */
		{ 'n' , 'n' , 'n' , 'n' , 'n' ,	' ' , ' ' , 'n' , ' ' , ' ' , 'n' , 'n' , 'n' , 'n' , 'n'}, /* n */
		{ 'v' , 'w' , 'w' , 'v' , 'n' ,	' ' , ' ' , 'q' , ' ' , ' ' , 'n' , 'n' , 'v' , 'w' , 'n'}, /* q */
		{ 'n' , 'n' , 't' , 't' , 'n' ,	' ' , ' ' , 'n' , ' ' , ' ' , 't' , 'u' , 'n' , 'n' , 't'}, /* t */
		{ 'u' , 'u' , 'n' , 'n' , 'n' ,	' ' , ' ' , 'n' , ' ' , ' ' , 'n' , 'u' , 'n' , 'n' , 'u'}, /* u */
		{ 'v' , 'n' , 'n' , 'v' , 'n' ,	' ' , ' ' , 'v' , ' ' , ' ' , 'n' , 'n' , 'v' , 'n' , 'n'}, /* v */
		{ 'n' , 'w' , 'w' , 'n' , 'n' ,	' ' , ' ' , 'w' , ' ' , ' ' , 'n' , 'n' , 'n' , 'w' , 'n'}, /* w */
		{ 'u' , 'u' , 't' , 't' , 'n' , ' ' , ' ' , 'n' , ' ' , ' ' , 't' , 'u' , 'n' , 'n' , 'x'}, /* x */


};


/* ASCII-to-DEC graphic characters */
enum symbol asc_dec[] = {
	'j', 'k', 'l', 'm', 'n', 'q', 't', 'u', 'v', 'w', 'x', ' ' };

void robot_init()
{
	/*
	 - Initialize robot to center of screen
	 - Show robot at center of screen
	*/
	mylice.x = screen.center.col;
	mylice.y = screen.center.row;
	mylice.curr_dir = IDLE;

	printf(CSI "%dm" CSI "%dm", BGBLACK, FGWHITE);
	CUP(mylice.x, mylice.y)
}

void robot_move(char ch)
{
	/*check if we are within the screen 
	and then proceede*/
	if (check_within_map_bounds() == 1) {
		initialize_map();
		enum direction new_dir;
		enum symbol new_off; /* Offset into asc_dec[] */
		char new_sym;	/* Symbol from asc_dec[] */
		char old_sym; 
		int new_x, new_y;

		// arrow key input
		if (ch == 'A' || ch == 'B' || ch == 'C' || ch == 'D') { 

			// calculate new direction
			new_x = mylice.x + del_x[ch - 'A'];
			new_y = mylice.y + del_y[ch - 'A'];

			/* New direction? */
			if (new_y < mylice.y)
				new_dir = NORTH;
			else if (new_y > mylice.y)
				new_dir = SOUTH;
			else if (new_x < mylice.x)
				new_dir = WEST;
			else
				new_dir = EAST;

			/* Get symbol offset */
			new_off = cell_sym[new_dir][mylice.curr_dir];
			new_sym = asc_dec[new_off];

			//check if there is a symbol at the location or not

			int x = convert_current_to_index(cur_x);
			int y = convert_current_to_index(cur_y);
			// modify the cell attributes
			if ((*array[layer_index][x][y]).CELL.explored == TRUE) {

				// If we detect that the new symbo is the "START_SYM" that is the "*" then we dont need to worry about the overlap \
				and the new symbol reamins the same 
				if ((*array[layer_index][x][y]).CELL.symb != START_SYM) {
					old_sym = (*array[layer_index][x][y]).CELL.symb;
					char resolved_symbol = overlap[new_off][old_sym - Overlap_Overhead];
					new_sym = resolved_symbol;
				}
			}
			

			/* Draw symbol if possible */

			EDLDM /* Enable DEC line drawing mode */

			draw_object(mylice.x, mylice.y, new_sym);

			mylice.curr_dir = new_dir;

			// Update mylice properties for the next move
            mylice.curr_dir = new_dir;
            mylice.oldx = mylice.x;
            mylice.oldy = mylice.y;
            mylice.old_dir = mylice.curr_dir;
            mylice.x = new_x;
            mylice.y = new_y;


			// ypdate the map coordinates
			prev_x = cur_x;
			prev_y = cur_y;
			cur_x += d_x[ch - 'A'];
			cur_y += d_y[ch - 'A'];
			CUP(mylice.x, mylice.y);
			EAM /* Enable ASCII mode */
			

		}
		// moving screen commands ctrl + key
		else if (ch == '^' || ch == '~' || ch == '>' || ch == '<') { 

			switch (ch) {
			case '^':  // CTRL + UP
				mylice.y += 1;
				break;

			case '~':  // CTRL + DOWN
				mylice.y -= 1;
				break;

			case '>':  // CTRL + RIGHT
				mylice.x -= 1;
				break;

			case '<':  // CTRL + LEFT
				mylice.x += 1;
				break;

			default:
				// Handle any other characters here, if necessary
				break;
			}

			EAM

		}
	}
	// if at the edge of the world update to make sure we dont fall
	else {
		mylice.x = mylice.oldx;
		mylice.y = mylice.oldy;
		mylice.curr_dir = mylice.old_dir;
		cur_x = prev_x;
		cur_y = prev_y; 
	}
} 



void move_cursor(char direction)
{
	// Check if the new position is within the map boundaries
	if (check_within_map_bounds() == TRUE) {
		// Store the current x and y positions as old positions
		mylice.oldx = mylice.x;
		mylice.oldy = mylice.y;

		// Update the x position based on the direction
		mylice.x = mylice.x + del_x[direction - 'A'];
		// Update the y position based on the direction
		mylice.y = mylice.y + del_y[direction - 'A'];

		// Set the current direction to IDLE after moving
		mylice.curr_dir = IDLE;
		// Update the current cursor x position
		cur_x += d_x[direction - 'A'];
		// Update the current cursor y position
		cur_y += d_y[direction - 'A'];

		// Move the cursor to the new (x, y) position on the screen
		CUP(mylice.x, mylice.y);
	}
	else {
		// If the new position is out of bounds, revert to the old x and y positions
		mylice.x = mylice.oldx;
		mylice.y = mylice.oldy;

		// Revert the current direction to the previous direction
		mylice.curr_dir = mylice.old_dir;

		// Revert the cursor's x and y positions to their previous values
		cur_x = prev_x;
		cur_y = prev_y;
	}
}


void move_to_home(void) {

	
	// Minimum CUP values are (1,1) and maximum CUP values are (120, 120)

	// Reset current cursor x and y positions to the origin (0,0)
	cur_x = START_POSITION;
	cur_y = START_POSITION;

	// Reset previous cursor x and y positions to the origin (0,0)
	prev_x = START_POSITION;
	prev_y = START_POSITION;

	// Set the logical x position of 'mylice' to the center column of the screen
	mylice.x = screen.center.col;

	// Set the logical y position of 'mylice' to the center row of the screen
	mylice.y = screen.center.row;

	// Set the current direction of 'mylice' to IDLE, indicating no ongoing movement
	mylice.curr_dir = IDLE;

	// Move the cursor to the new (x, y) position on the screen
	CUP(mylice.x, mylice.y)

	// Store the current x and y positions as old positions for future reference
	mylice.oldx = mylice.x;
	mylice.oldy = mylice.y;

	// Ensure the current direction remains IDLE after moving to home
	mylice.curr_dir = IDLE;

	// Exit the function
	return;
}
