
/* 1. file_exists: Checks if a given file exists by attempting to open it in read mode.
 * 2. file_open: Handles opening a file, initializing it if it doesn't exist, and reading its content if it does.
 * 3. file_init: Initializes a new file by setting up a header record and empty layer records.
 * 4. read_layer_status: Reads the status of layers from a file and updates an array to track the active cells in each layer.
 * 5. add_to_the_file: Writes a specified cell's data to its corresponding position in the file.
 * 6. file_debug: Prints out debug information about the file structure, specifically the header and cell records.
 * 7. end_task: Marks the last active cell in a task as the end by setting its `Next_record` field to -1.
 * 8. read_the_file: Reads data from the file into a structured array, initializing any necessary data structures along the way.
 */

#define _CRT_SECURE_NO_WARNINGS
#include "layer.h"
#include "map.h"
#include "VT100.h"
#include "screen.h"
#include "robot.h"
#include "file_structure.h"
move_state = FALSE;


cur_layer = INIT;




// Initialize the array iif opening the file for the firt time 
void initialize_layer_check() {

    for (int layer = 0; layer <= MAX_LAYER; layer++) {
        layer_check[layer] = -1; // initialzing the layers to -1 to begin with
    }

}