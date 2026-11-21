/*
 - MAP
    - Clear Screen - To clear the screen befre printing
    - MAP_Initialize - initialize the cell for us to travel
    - convert current to index - converts current map coordinate to corresponding index value
    - save_character_and_position - saves the character and the position to the array
    - print_character - prints the visibal map to the screen
    - shift_screen - shifts the screen cooresponding to the key innput thats deteccted
    - check_within_map_bounds - Make sure that the we stay within the map adn not fall of edge of the world
    - delete_cell - delets the cell charactersticks and makes it unactive
*/


#include "map.h"
#include "screen.h"
#include "VT100.h"
#include<conio.h>
#include "layer.h"
#include "robot.h"
#include "file_structure.h"




// directional array to help update the map coordinates
short de_y[] = { 1, -1, 0, 0 };
short de_x[] = { 0, 0, -1, 1 };

// coordinates coresponding to the map
cur_x = INIT; // column
cur_y = INIT; // row

// check if actually using them delete if not
prev_x = INIT;
prev_y = INIT;

void clear_screen() {
    // Clear the screen and reset the scrollback buffer
    printf("\033[2J\033[H\033[3J");
    fflush(stdout);  // Ensure the command is sent to the terminal immediately
}

void initialize_map() {
    // get the current index
    int lon = convert_current_to_index(cur_x);
    int lat = convert_current_to_index(cur_y);
    // Allocate layer if not already allocated
    if (array[layer_index] == NULL) {
        array[layer_index] = malloc(LATS * sizeof(RECORD**));
        for (int j = 0; j < LATS; j++) {
            array[layer_index][j] = NULL;
        }
    }

    // Allocate longitude if not already allocated
    if (array[layer_index][lon] == NULL) {
        array[layer_index][lon] = malloc(LONS * sizeof(RECORD*));
        for (int k = 0; k < LONS; k++) {
            array[layer_index][lon][k] = NULL;
        }
    }

    // Allocate CELL at (lon, lat) if not already allocated
    // initialize the value of the cell characterstics 
    if (array[layer_index][lon][lat] == NULL) {
        array[layer_index][lon][lat] = malloc(sizeof(RECORD));
        int lattitude = convert_current_to_index(cur_y);
        int longitude = convert_current_to_index(cur_x);

        (*array[layer_index][lon][lat]).CELL.Bgcolor = FALSE;
        (*array[layer_index][lon][lat]).CELL.level = cur_layer;
        (*array[layer_index][lon][lat]).CELL.Fri = FRICTION;
        (*array[layer_index][lon][lat]).CELL.Ritter = RITTERBARIUM;
        (*array[layer_index][lon][lat]).CELL.Radi = RADIATION;
        (*array[layer_index][lon][lat]).CELL.Ice_Perc = ICE_PERCANTAGE;
        (*array[layer_index][lon][lat]).CELL.explored = FALSE;
        (*array[layer_index][lon][lat]).CELL.soil_type = 'R'; 
    }
}

// function to convert the map coordinate to index for the array
int convert_current_to_index(int current_position) {
    return  OFFSET - current_position;
}



void print_character(void) { // to be added to the header file as extern
    int longitude_number = 0;
    int lattitude = 0;
    int cell_cup_x = 0;
    int cell_cup_y = 0;
    char cell_symbol;
    /*Clearing the screen before printing the new screen*/
    clear_screen();
    EDLDM // enabling drawing MODE VERY IMPORTANT
        while (longitude_number < LONS) {
            if (array[layer_index][longitude_number] != NULL &&  // checking if the cell exists
                array[layer_index][longitude_number][lattitude] != NULL &&           // and is explored 
                (*array[layer_index][longitude_number][lattitude]).CELL.explored == TRUE) {
                cell_cup_x = (*array[layer_index][longitude_number][lattitude]).CELL.CUP_x; // temp variables to save the x and y coordinates 
                cell_cup_y = (*array[layer_index][longitude_number][lattitude]).CELL.CUP_y;
                cell_symbol = (*array[layer_index][longitude_number][lattitude]).CELL.symb;
                if (cell_cup_x > screen.min.col && cell_cup_y > screen.min.row &&
                    cell_cup_x < screen.max.col && cell_cup_y < screen.max.row) {
                    if ((*array[layer_index][longitude_number][lattitude]).CELL.Bgcolor != FALSE) {
                        CUP(cell_cup_x, cell_cup_y);
                        printf(CSI "%dm", (*array[layer_index][longitude_number][lattitude]).CELL.Bgcolor);
                        _putch(cell_symbol);
                        printf(CSI "%dm", BGBLACK);

                    }
                    else {

                        CUP(cell_cup_x, cell_cup_y);
                        _putch(cell_symbol);

                    }
                }
            }

            lattitude++;
            if (lattitude == LATS) {
                longitude_number++;
                lattitude = 0;
            }
        }

    EAM /* Enable ASCII mode again */
        return;
}



int check_within_map_bounds(void) {

    int lattitude = convert_current_to_index(cur_y);
    int longitude = convert_current_to_index(cur_x);

    if (lattitude < 0 || lattitude > LATS - 1 || longitude > LONS - 1 || longitude < 0) { // If the coordinates are outside the map we dont want to put anything on screen, nor store the data and set the coordinates back to the acceptable ones

        return -1;
    }
    else {
        return 1;
    }
}
