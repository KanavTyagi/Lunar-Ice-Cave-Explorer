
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

// at the start then it will be updated 
move_state = FALSE;


cur_layer = FALSE; // at the start then it will be updated 

// we are starting at layer 0
// layer 0 is the highest
 

// We get the direction as the input and if it is -1 then we ARE GOING A LAYER U
// OTHERWISE WE ARE MOVING DOWN 

void change_layer(int direction) {

    // Error handeling if trying to go out of bound 
    const char* boundaryMessage = direction == -1 ? "At the top!!" : "At the Bottom!!";

    // if going up need to check the upper bound which is 0
    // Other wise the layer to check is 99 ehich is KAYERS - 1
    int boundaryLayer = direction == -1 ? 0 : LAYERS - 1;

    // Going up the true case and false is going down 
    int colorOnExit = direction == -1 ? BGRED : BGGREEN;
    int colorOnEntry = direction == -1 ? BGGREEN : BGRED;

    // Check if already at the boundary layer
    if (cur_layer == boundaryLayer) {
        print_msg(boundaryMessage);
        return;
    }

    // Common operations for changing layers
    int lattitude = convert_current_to_index(cur_y);
    int longitude = convert_current_to_index(cur_x);

    // creating the cell with the portal
    initialize_map();
    (*array[layer_index][longitude][lattitude]).CELL.Bgcolor = colorOnEntry;

    // Saving it in the array adn the file
    draw_object(mylice.x, mylice.y, START_SYM);

    // Update file based on the previous layer cell state
    int lat = convert_current_to_index(cur_y);
    int lon = convert_current_to_index(cur_x);

    int temp = FALSE; // will helo us check the layer permisinon later 
    if (move_state == TRUE) {
        temp = (*array[layer_index][lon][lat]).CELL.Next_record;
        (*array[layer_index][lon][lat]).CELL.Next_record = -1;
        fseek(file_pointer, (*array[layer_index][lon][lat]).CELL.Cur_record * sizeof(RECORD), SEEK_SET);
        fwrite(array[layer_index][lon][lat], sizeof(RECORD), ELEMENT_COUNT, file_pointer);
        move_state = FALSE;
    }
    else if (move_state == FALSE) {
        update_last_active_cell();  // This function would handle the checking and updating of the last active cell
    }

    // Change layer
    cur_layer += direction;
    layer_permission(temp);

    initialize_map();
    (*array[layer_index][longitude][lattitude]).CELL.Bgcolor = colorOnExit;
    draw_object(mylice.x, mylice.y, START_SYM);
    mylice.curr_dir = IDLE;
    print_character();
}

// Helper function to handle the last active cell movement for 
void update_last_active_cell() {
    RECORD temp_header;
    RECORD temp_record;
    fseek(file_pointer, START_OF_FILE, SEEK_SET);
    fread(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
    fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    int next = temp_record.CELL.Next_record; 
    while (next > 0) {
        fseek(file_pointer, next * sizeof(RECORD), SEEK_SET);
        fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
        if (temp_record.CELL.Next_record == temp_header.HEADER.deleted_cell_number ||
            temp_record.CELL.Next_record == temp_header.HEADER.next_available) {
            temp_record.CELL.Next_record = -1;
            printf("Change");
            (void)_getch();
            fseek(file_pointer, next * sizeof(RECORD), SEEK_SET);
            fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
            break;
        }
        next = temp_record.CELL.Next_record;
    }
}

 


void layer_permission(int record_num) {
    // Check if the current layer (`cur_layer`) is already accessible in the `layer_access` array
    if (layer_access[0] == cur_layer || layer_access[1] == cur_layer) {
        if (layer_access[0] == cur_layer) {
            layer_index = 0; // Set `layer_index` to 0 indicating the first layer is active
        }
        else {
            layer_index = 1; 
        }

        // remove this later or ind a better way to do this 
        RECORD temp_record;

        // Move the file pointer to the position of the current layer's header record
        fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
        // Read the layer's header record from the file
        fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        int first_active = temp_record.CELL.Next_record;// Get the first active record in the layer

        int next_value = first_active; // Initialize `next_value` to traverse the linked records

        // Save the current cursor positions to restore later
        int old_x = cur_x;
        int old_y = cur_y;

        while (next_value > 0) {

            // Move the file pointer to the current active record's position
            fseek(file_pointer, next_value * sizeof(RECORD), SEEK_SET);
            // Read the current active record from the file
            fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);


            int lon_index = convert_current_to_index(temp_record.CELL.x_coord); // The x index (converting from the longitude number) 
            int lat_index = convert_current_to_index(temp_record.CELL.y_coord); // The y index (converting from the lattitude number)


            // for creating the array 
            // These are needed by the initialize mmap function to create the space for them dynamically 
            cur_x = temp_record.CELL.x_coord;
            cur_y = temp_record.CELL.x_coord;

            initialize_map();

            // populating the array 

            array[layer_index][lon_index][lat_index] = malloc(sizeof(RECORD));

            // Copy the data from the file to the array (Program  Memmory )
            (*array[layer_index][lon_index][lat_index]) = temp_record;


            // moving to then next Record
            next_value = temp_record.CELL.Next_record;
            if (next_value == -1 && record_num != 0) {
                // need to be executed when we reach the last record 
                // write the updated one to the array and to the file
                printf("DETECTEED Changing ");
                (void)_getch();
                temp_record.CELL.Next_record = record_num;
                fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                (*array[layer_index][lon_index][lat_index]) = temp_record;

            }
            else if (next_value == -1 && record_num == 0) {
                // If reached the last record and `record_num` is zero
                RECORD temp_header;
                // Move the file pointer to the beginning of the file to read the header
                fseek(file_pointer, 0, SEEK_SET);
                fread(&temp_header, sizeof(RECORD), 1, file_pointer); // Read only one RECORD (header)

                if (temp_header.HEADER.deleted_cell_number == -1) {
                    // If there are no deleted cells, set `Next_record` to `avail_record`
                    temp_record.CELL.Next_record = avail_record;
                    // Move the file pointer to the current record's position
                    fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                    // Write the updated record back to the file
                    fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                    // Update the array with the modified record
                    (*array[layer_index][lon_index][lat_index]) = temp_record;
                }
                else {
                    // If there are deleted cells, link to the first deleted cell
                    temp_record.CELL.Next_record = temp_header.HEADER.deleted_cell_number;
                    // Move the file pointer to the current record's position
                    fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                    // Write the updated record back to the file
                    fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                    // Update the array with the modified record
                    (*array[layer_index][lon_index][lat_index]) = temp_record;
                }
            }


        }

        cur_x = old_x;
        cur_y = old_y;
        return; // Exit the function as permission is already granted
    }

        
    

    else {
        // This will be triggered if the layer is not accessable to us in the program memmory 
        // Switch to the alternate screen buffer for user interaction
        printf(CSI "?1049h"); 

        CUP(1,1)

        int overwrite_index = -1; // Initialize `overwrite_index` to an invalid value


         // Loop to get valid user input for selecting which layer to overwrite
        while (overwrite_index != 0 && overwrite_index != 1) {
            printf("Select Layer to overwrite: \n");
            printf("Press 0 to overwrite Layer %d\n", layer_access[0]); // Option to overwrite first accessible layer
            printf("Press 1 to overwrite Layer %d\n", layer_access[1]); // Option to overwrite second accessible layer

            (void)scanf("%d", &overwrite_index); // Read user input for layer selection
            //(void)_getch(); // Wait for a key press 

            // Validate the user response 
            if (overwrite_index != 0 && overwrite_index != 1) {
                printf("Invalid Input\n");
            }

        }

        // Update the `layer_access` array to reflect the change in layer access
        layer_access[overwrite_index] = cur_layer; // updating the layer access to reflect the change in the layer
        layer_index = overwrite_index; // Set `layer_index` to the selected overwrite index

        // erase the older array at the index 
        // erase the layer from th program memmory 
        free(array[overwrite_index]);
        array[overwrite_index] = NULL; // Set the pointer to NULL to avoid garbage values 

        // To be done


        // Moving back to the main screen 
        /* Back to Main screen */
        printf(CSI "?1049l");
        // Check if the current layer has active cells 
        if (layer_check[cur_layer] > 0) { // active layer if true
            RECORD temp_record;

            // Move the file pointer to the position of the current layer's header record
            fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
            // Read the layer's header record from the file
            fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

            int first_active = temp_record.CELL.Next_record;// Get the first active record in the layer

            int next_value = first_active; // Initialize `next_value` to traverse the linked records

            // Save the current cursor positions to restore later
            int old_x = cur_x;
            int old_y = cur_y;

            // Traverse through the linked list of active records in the layer
            while (next_value > 0) {

                // Move the file pointer to the current active record's position
                fseek(file_pointer, next_value * sizeof(RECORD), SEEK_SET);
                // Read the current active record from the file
                fread(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

                int layer_index = overwrite_index; // getting the layer index 
                int lon_index = convert_current_to_index(temp_record.CELL.x_coord); // The x index (converting from the longitude number) 
                int lat_index = convert_current_to_index(temp_record.CELL.y_coord); // The y index (converting from the lattitude number)


                // for creating the array 
                // These are needed by the initialize mmap function to create the space for them dynamically 
                cur_x = temp_record.CELL.x_coord;
                cur_y = temp_record.CELL.x_coord;

                initialize_map();

                // populating the array 

                array[layer_index][lon_index][lat_index] = malloc(sizeof(RECORD));

                // Copy the data from the file to the array (Program  Memmory )
                (*array[layer_index][lon_index][lat_index]) = temp_record;


                // moving to then next Record
                next_value = temp_record.CELL.Next_record;
                if (next_value == -1 && record_num != 0) {
                    // need to be executed when we reach the last record 
                    // write the updated one to the array and to the file
                    printf("DETECTEED Changing ");
                    (void)_getch(); 
                    temp_record.CELL.Next_record = record_num;
                    fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                    fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                    (*array[layer_index][lon_index][lat_index]) = temp_record;

                }
                else if (next_value == END && record_num == FALSE) {
                    // If reached the last record and `record_num` is zero
                    RECORD temp_header;
                    // Move the file pointer to the beginning of the file to read the header
                    fseek(file_pointer, START_OF_FILE, SEEK_SET);
                    fread(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer); // Read only one RECORD (header)

                    if (temp_header.HEADER.deleted_cell_number == END) {
                        // If there are no deleted cells, set `Next_record` to `avail_record`
                        temp_record.CELL.Next_record = avail_record;
                        // Move the file pointer to the current record's position
                        fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                        // Write the updated record back to the file
                        fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                        // Update the array with the modified record
                        (*array[layer_index][lon_index][lat_index]) = temp_record;
                    }
                    else {
                        // If there are deleted cells, link to the first deleted cell
                        temp_record.CELL.Next_record = temp_header.HEADER.deleted_cell_number;
                        // Move the file pointer to the current record's position
                        fseek(file_pointer, (temp_record.CELL.Cur_record) * sizeof(RECORD), SEEK_SET);
                        // Write the updated record back to the file
                        fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                        // Update the array with the modified record
                        (*array[layer_index][lon_index][lat_index]) = temp_record;
                    }
                }


            }
            // Restoring the original cursor values 
            // This is important so that we mmove to the exact sam ecoordiantes that we exited the last layer from 
            cur_x = old_x;
            cur_y = old_y;

        }

    }

}




void move_to_top() {

    // oUR TOP LAYER IS 0
    if (cur_layer == 0) {
        return;
    }

    
    
    // IF NOT IN THE TOP LAYER THEN MOVE THER 
    // CHANGING THE CUR _LAYER IS ENGOUGH FOR THAT
    cur_layer = 0;
    mylice.curr_dir = IDLE;

    //Print the top layer 
    print_character();

}

void move_to_bottam() {

   

    int i = cur_layer;
    // check until you reach a empty layer
    while (array[i] != NULL) {
        i++;
    }
    // check if in the end layer already 
    if (cur_layer == i - 1) {
        return;
    }
    
    // If not move to the bottam layer 
    cur_layer = i - 1;
    initialize_map();
    mylice.curr_dir = IDLE;
    print_character();
    return;
}

// Initialize the array iif opening the file for the firt time 
void initialize_layer_check() {

    for (int layer = 0; layer <= MAX_LAYER; layer++) {
        layer_check[layer] = -1; // initialzing the layers to -1 to begin with
    }

}
