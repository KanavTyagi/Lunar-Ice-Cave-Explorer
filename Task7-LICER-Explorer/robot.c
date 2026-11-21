/*
 * Robot Functionality:
 *
 * - robot_init: Initializes the robot's starting position at the center of the screen and displays the starting symbol.
 * - portable_sleep: Implements sleep function that pauses execution for a specified number of milliseconds.
 * - check_status: Checks the battery level and radiation status of the robot, handling battery replacement if necessary.
 * - print_licer: Displays the robot (Licer) at its current position.
 * - display_licer_grid: redraws the grid based on Licer's movements and updates.
 * - Licer_move: Handles the movement of the Licer, checks for obstacles, updates its position, and manages layer transitions.
 * - licer_penalty: Applies penalties based on the current cell's properties, affecting battery and other robot parameters.
 */


#include "VT100.h"
#include "screen.h"
#include "robot.h"
#include "map.h"
#include "layer.h"
#include "file_structure.h"
#include <stdbool.h>
#include <math.h>
 
int Layer_changed = FALSE; // Have not changed layer
battery_status = TRUE; // Battery is good enough to travel at the start 
radiation_status = TRUE; // Radiation Level acceptable 

ICE_X = 0;
ICE_Y = 0;
ICE_LAYER = 0;


speed = 50; 

// For the sleep function 
#ifdef _WIN32
#include <Windows.h>
#else
#include <unistd.h>
#endif


void portable_sleep(unsigned milliseconds) {

#ifdef _WIN32 // If working on a windows setup 
	Sleep(milliseconds); // Windows uses milliseconds in Sleep
#else // If working on a diffren platform 
	usleep(milliseconds * 1000); // Convert milliseconds to microseconds for usleep
#endif
}

int recur_count = FALSE; // Initially no recursion has taken place  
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
short d_y[] = { 1 , -1 , 0 , 0 };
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

// initializong the Licer Task 7 
void Licer_init() {
	Licer.x = screen.center.col;
	Licer.y = screen.center.row;
	//Licer.curr_dir = IDLE;
	printf(CSI "%dm" CSI "%dm", BGBLACK, FGWHITE);
	CUP(mylice.x, mylice.y);

		// Initializing the Licer data

	Licer.battery = MAX_BATTERY; 
	Licer.radiation = (*array[cur_layer][OFFSET][OFFSET]).CELL.Radi;

	 //Initially we will have a second bridge and a spare battery as the payload and not carry the decontamination unit 
	

	Licer.Payload.Batery = TRUE;
	Licer.Payload.Bridge = TRUE;
	Licer.Payload.Decomposition = FALSE; 

	// Configure the speed of the Licer 

	char val;
	int speed_read; 
	printf(CSI "?1049h");
	CUP(1, 1);

	printf("\nThe default speed for the Licer is set to : 500 milliseconds per cell\n"); 
	printf("To change Press Y : ");
	val = _getch();
	printf("%c", val);
	if (val == 'Y' || val == 'y') {
		printf("\nEnter New time taken to travel each cell (in milliseconds): ");
		scanf("%d", &speed_read);
		getchar();
		speed = speed_read; 
	}
	

	printf(CSI "?1049l");



}


// In this function we will check the battery level adn if it is below the requirement then change the battery othervise
int check_status(void) {


	// If the battery is below the critiacl then we need to check 
	// The decomposition of the 
	if (Licer.battery < (CRITICAL_BATTERY + 0.01)) {
		// Now we need to check if we have a spare battery in the payload
		
		if (Licer.Payload.Batery == TRUE) {
			// Since the remaining battery will be dead after we change it
			Licer.Payload.Batery = FALSE; 
			

			// Now we need to reflect that the battery if refilled 
			Licer.battery = 150.0;
			return TRUE;

		}	
		else {
			battery_status = -1;
			return FALSE;
		}
	}
	// Now checking the radiation 

	if (Licer.radiation >= MAX_RAD) {
		radiation_status = -1;
		return FALSE;
	}
}


//void Licer_move() {
//
//	// first needs to check the adjacent cells to see if they exist
//	int longi = convert_current_to_index(cur_x);
//	int latti = convert_current_to_index(cur_y);
//	// Check if the current cell esists or not 
//	/*CUP(20,1)
//	printf("Recurs. : number %d", recur_count); */
//	recur_count++;
//	CUP(1, 1)
//	printf("cur X : %d cur Y : %d ", longi, latti);
//	(void)_getch(); 
//	if ((*array[cur_layer][longi][latti]).CELL.Ice_Perc == 100) {
//		print_msg("Water Found");
//		return TRUE;
//	}
//	// up 
//	if (array[cur_layer][longi][latti - 1] != NULL && (*array[cur_layer][longi][latti-1]).CELL.explored == TRUE) {
//		
//		int temp_y = cur_y;
//		licer_penalty(longi, latti);
//		cur_y++; 
//
//		Licer_move();
//		cur_y = temp_y;
//	
//	}
//	// Right 
//
//	if (array[cur_layer][longi + 1][latti] != NULL && (*array[cur_layer][longi + 1][latti]).CELL.explored == TRUE) {
//		licer_penalty(longi, latti);
//		int temp_x = cur_x;
//		cur_x--;
//		Licer_move();
//		cur_x = temp_x;
//
//	}
//	// check down 
//	if (array[cur_layer][longi][latti + 1] != NULL && (*array[cur_layer][longi][latti + 1]).CELL.explored == TRUE) {
//		licer_penalty(longi, latti);
//		int temp_y = cur_y; 
//		cur_y--;
//		Licer_move();
//		cur_y = temp_y; 
//	}
//
//	
//	//Left 
//	if (array[cur_layer][longi - 1][latti] != NULL && (*array[cur_layer][longi - 1][latti]).CELL.explored == TRUE) {
//		int temp_x = cur_x;
//		licer_penalty(longi, latti);
//		cur_x++;
//		Licer_move(); 
//		cur_x = temp_x;
//	}
//	else {
//		print_msg("NO WATER");
//		return FALSE;
//	}
//
//}

void print_licer(void){



	CUP(Licer.x, Licer.y);
	printf(CSI "%dm", BGBLACK);

	printf(CSI "%d;%dm%c", BGWHITE, FGRED , 'ô'); // '§'  

	printf(CSI "0m"); /* Restore FG & BG colour */
	portable_sleep(speed);


}
// This function is used to display the licer's move adn has a delay built in to
void display_licer_grid(void) {

	// Clear the screen 
	/*printf("\033[2J\033[H\033[3J");

	fflush(stdout); */

	EDLDM // enabling drawing MODE VERY IMPORTANT


	// We would checck the first 100 longitudes adn their corresposnding lattitudes 
	for (int y = LOOP_START; y < LONS ; y++) {
		for (int x = LOOP_START; x < LATS; x++) {

			// Before we print need to make sure that the cells exists and have been travelled to 
			if (LICER_array[cur_layer] != NULL &&
				LICER_array[cur_layer][x] != NULL &&
				LICER_array[cur_layer][x][y] != NULL) {
				if (LICER_array[cur_layer][x][y]->CELL.path_explored == TRUE) {
					// Temp variables to print the cells on the screen
					int x_corod = LICER_array[cur_layer][x][y]->CELL.CUP_x;
					int y_corod = LICER_array[cur_layer][x][y]->CELL.CUP_y;

					// Making sure we only print the cells within the screen
					if (x_corod > screen.min.col && y_corod > screen.min.row &&
						x_corod < screen.max.col && y_corod < screen.max.row) {
						CUP(x_corod, y_corod)

							char sym_to = LICER_array[cur_layer][x][y]->CELL.symb;

						_putch(sym_to);

					}
				}
				else {
					printf(' '); 
				}

				


				
			}
			else {
				//printf(" ");  // Print a dot for unexplored cells
			}
		}
	}
	EAM /* Enable ASCII mode again */

		print_stats(); 
	return; 
}


int Licer_move() {
	// First, convert the current coordinates to indices
	int longi = convert_current_to_index(cur_x);
	int latti = convert_current_to_index(cur_y);

	licer_penalty(longi, latti);

	if (!check_status()) {

		return FALSE;
	}


	// If LICEr goes out of screen
	// Dont neeed to cehck for the x as it cant exit through the side 
	if (Licer.y < screen.min.row || Licer.y > screen.max.row) {
		// if it is less then we jit need to change the cup values of everything by that 
		// if it is more then change accordingly 
		clear_screen(); 
		int change_in_y = 0; 

		if (Licer.y < screen.min.row) {
			change_in_y = 1;

		}
		else {
			change_in_y = -1;
		}

	//	//Need to run a loop to change all the values of the LICer array
		int longitude_number = INIT;
		int i = INIT;
		int lattitude = INIT;
		while (i < LAYERS) {
			if (LICER_array[i] != NULL && LICER_array[i][longitude_number] != NULL &&  // checking if the cell exists
				LICER_array[i][longitude_number][lattitude] != NULL &&           // and is explored 
				(*LICER_array[i][longitude_number][lattitude]).CELL.path_explored == TRUE) {

				// update the cup coord
				(*LICER_array[i][longitude_number][lattitude]).CELL.CUP_y += change_in_y;
				(*array[cur_layer][longitude_number][lattitude]).CELL.CUP_y += change_in_y; // plus 1 as the screen coordinates are weird, going down increments them by one
				 //coordinates have been shifted, ready to print

			}
			lattitude++;
			if (lattitude == LATS) {
				longitude_number++;
				lattitude = INIT;
			}
			if (longitude_number == LONS) {
				i++;
				longitude_number = INIT;
			}
		}

		print_character();
	}



	

	// Boundary check for current cell
	if (longi < INIT || longi > LONS || latti < INIT || latti > LATS) {
		// Out of bounds
		return FALSE;
	}

	// First, check if the layer itself is not allocated
	if (array[cur_layer] == NULL) {
		// Layer does not exist
		return FALSE;
	}

	// Next, check if the longitude array within this layer is not allocated
	if (array[cur_layer][longi] == NULL) {
		// Longitude array does not exist
		return FALSE;
	}

	// Finally, check if the specific cell at the longitude and latitude is not allocated
	if (array[cur_layer][longi][latti] == NULL) {
		// Cell does not exist
		return FALSE;
	}

	// Now it's safe to check if the cell has been explored
	if (array[cur_layer][longi][latti]->CELL.path_explored == TRUE) {
		// Already visited in current path
		return FALSE;
	}


	initialize_Lice();
	// Mark the current cell as path_explored
	array[cur_layer][longi][latti]->CELL.path_explored = TRUE;
	// Reseting the flag here so that we know that we have movedd before we reset it 

	//Layer_changed = FALSE;
	// IMPORTANT
	LICER_array[cur_layer][longi][latti] = array[cur_layer][longi][latti];  // Copy the cell to LICER_array

	// Not the best place to call should call every time there is a return statement 
	display_licer_grid();  // Display the grid with the updated path

	print_licer();


	// Check if the current cell contains ice
	if (array[cur_layer][longi][latti]->CELL.Ice_Perc == ICE_FOUND) {
		print_msg("Water Found");
		ICE_X = cur_x;
		ICE_Y = cur_y;
		ICE_LAYER = cur_layer;

		//(void)_getch();
		return TRUE;
	}



	// Explore adjacent cells
	int found = FALSE;


	// we will be checking the  cell using a for loop 

	for (int i = LOOP_START; i < DIRECTIONS; i++) {
		Layer_changed = FALSE;
		// Creating variables to chek the adjacent cells
		int new_x_index = longi + del_x[i];
		int new_y_index = latti + del_y[i];


		// Need to check if the cell exists adn if it does
		// that can we explore it or not

		if (array[cur_layer] != NULL &&
			array[cur_layer][new_x_index] != NULL &&
			array[cur_layer][new_x_index][new_y_index] != NULL &&
			array[cur_layer][new_x_index][new_y_index]->CELL.explored == TRUE &&
			array[cur_layer][new_x_index][new_y_index]->CELL.path_explored == FALSE) {

			// Need to move the licer Here
			Licer.x = Licer.x + del_x[i];
			Licer.y = Licer.y + del_y[i];

			
			// Creating temp variable
			int temp_y = cur_y;
			int temp_x = cur_x;
			int temp_layer = cur_layer;

			cur_x = cur_x + d_x[i];
			cur_y = cur_y + d_y[i];

			if (Licer_move() == TRUE) {


				if (temp_layer != cur_layer) {
					clear_screen();
				}
				///////////////////
				cur_x = temp_x;
				cur_y = temp_y;
				Licer.x -= del_x[i];
				Licer.y -= del_y[i];
				cur_layer = temp_layer;

				// Display the updated position
				licer_penalty(longi, latti);
				display_licer_grid();
				print_licer();
				///////////
				return TRUE;
			}

			cur_x = temp_x;
			cur_y = temp_y;
		}
	}


	// The following are to be used in case there is no traavelable Cell 
	// right next to us so we are going to use the canada arm junior
	// to check the cells one over and if they are then we would use 
	// Bridge to go to that cell and then keep the bridge back 


	// Since we would need to use the canada arm junior to check the cells 
	// We would need to implement the energy loss due to its use 
	// adn if the lice is about to execute this peace of code then that would mean the use of the canada arm junior

	Licer.battery -= CANADA_ARM_COST;


	// loop to check the surrounding cells 
	for (int i = LOOP_START; i < DIRECTIONS; i++) {
		Layer_changed = FALSE;
		// Creating variables to chek the adjacent cell's adjacent cell
		int new_x_index = longi + 2 * del_x[i];
		int new_y_index = latti + 2 * del_y[i];


		// Need to check if the cell exists adn if it does
		// that can we explore it or not

		if (array[cur_layer] != NULL &&
			array[cur_layer][new_x_index] != NULL &&
			array[cur_layer][new_x_index][new_y_index] != NULL &&
			array[cur_layer][new_x_index][new_y_index]->CELL.explored == TRUE &&
			array[cur_layer][new_x_index][new_y_index]->CELL.path_explored == FALSE) {

			// Cost to use the bridge 
			Licer.battery -= BRIDGECOST;


			// Need to move the licer Here
			Licer.x = Licer.x + 2 * del_x[i];
			Licer.y = Licer.y + 2 * del_y[i];


			// Creating temp variable
			int temp_y = cur_y;
			int temp_x = cur_x;
			int temp_layer = cur_layer;
			cur_x = cur_x + 2 * d_x[i];
			cur_y = cur_y + 2 * d_y[i];

			if (Licer_move() == TRUE) {

				if (temp_layer != cur_layer) {
					clear_screen();
				}
				///////////////
				cur_x = temp_x;
				cur_y = temp_y;
				Licer.x -= 2 * del_x[i];
				Licer.y -= 2 * del_y[i];
				temp_layer = cur_layer;
				Licer.battery -= BRIDGECOST;
				licer_penalty(longi, latti);
				// Display the updated position
				display_licer_grid();
				print_licer();
				////////////////
				return TRUE;
			}

			cur_x = temp_x;
			cur_y = temp_y;
		}
	}

	if (array[cur_layer][longi][latti]->CELL.Bgcolor > FALSE && Layer_changed == FALSE) {
		Layer_changed = TRUE;

		clear_screen();

		if (array[cur_layer][longi][latti]->CELL.Bgcolor == BGRED) {
			cur_layer++; // Transition to the next layer
			initialize_Lice();
			LICER_array[cur_layer][longi][latti] = array[cur_layer][longi][latti];
			/*printf("Transitioning to layer %d\n", cur_layer);*/
			/*(void)_getch();*/
			return Licer_move(); // Continue searching in the new layer
		}
		// The resone this will not work as of now is that when it jumps to the new layer it will detect the new one and go back\
		to the old layer and be caught in kind of a loop 
		else if (array[cur_layer][longi][latti]->CELL.Bgcolor == BGGREEN) {
			cur_layer--; // Transition to the Previous layer layer 
			initialize_Lice();
			LICER_array[cur_layer][longi][latti] = array[cur_layer][longi][latti];
			/*printf("Transitioning to layer %d\n", cur_layer);*/
			/*(void)_getch();*/
			return Licer_move(); // Continue searching in the layer
		}

	}
	return FALSE;
}









void licer_penalty(int lon, int lat) {

	Licer.radiation += (*array[cur_layer][lon][lat]).CELL.Radi;
	// Battery loss due to radiation 
	int radi_cost = 0.25 * (*array[cur_layer][lon][lat]).CELL.Radi;

	// Add the penalaties 
	Licer.battery = Licer.battery - MOVING_COST - radi_cost;

	// For Soil Type 
	if ((*array[cur_layer][lon][lat]).CELL.soil_type == 'P') {
		Licer.battery -= 0.25;
	}
	// Penalty for friction 
	float friction_factor = (*array[cur_layer][lon][lat]).CELL.Fri;

	float friction_cost = (abs(friction_factor) - 5.0) / 5.0;

	Licer.battery = Licer.battery -  friction_cost;



	// Not using constants as these are the only place we are using these nuumbers 
	// Ritter can be either 1 2 or 3 adn depending on that we will levy the bonous  
	if ((*array[cur_layer][lon][lat]).CELL.Ritter == 1) {

		// If it is one then he bonus is 0.5 
		Licer.battery += 0.5;
	}
	else if ((*array[cur_layer][lon][lat]).CELL.Ritter == 2) {
		// If it is 2 then he bonus is 2.5 
		Licer.battery += 2.5;
	}
	else if ((*array[cur_layer][lon][lat]).CELL.Ritter == 3) {
		// If it is 3 then he bonus is 5.0  
		Licer.battery += 5.0;
	}
}
