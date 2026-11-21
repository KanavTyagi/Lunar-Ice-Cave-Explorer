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
cur_x = 0; // column
cur_y = 0; // row

// check if actually using them delete if not
prev_x = 0;
prev_y = 0;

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
        (*array[layer_index][lon][lat]).CELL.x_coord = cur_x;
        (*array[layer_index][lon][lat]).CELL.y_coord = cur_y;
        (*array[layer_index][lon][lat]).CELL.Bgcolor = FALSE;
        (*array[layer_index][lon][lat]).CELL.level = cur_layer;
        (*array[layer_index][lon][lat]).CELL.Fri = FRICTION;
        (*array[layer_index][lon][lat]).CELL.Ritter = RITTERBARIUM;
        (*array[layer_index][lon][lat]).CELL.Radi = RADIATION;
        (*array[layer_index][lon][lat]).CELL.Ice_Perc = ICE_PERCANTAGE;
        (*array[layer_index][lon][lat]).CELL.explored = FALSE;

    }
}

// function to convert the map coordinate to index for the array
int convert_current_to_index(int current_position){
	return  OFFSET - current_position;
}

// saving the cell attrabutes to the array
void save_character_and_position(char symbol, int x, int y) {
    int lattitude = convert_current_to_index(cur_y);
    int longitude = convert_current_to_index(cur_x);
    
    CUP(1,1) 
    printf("%d : avail Record", avail_record); 
    // Check if the Cell has already been explored or not 
    if ((*array[layer_index][longitude][lattitude]).CELL.explored == TRUE){

        // if it has already been created then we would only need to update the symbol and nothing else 
        (*array[layer_index][longitude][lattitude]).CELL.symb = symbol;
    }
    else {
        // If the Cell has not already been Visted then we would Input all the necessary characteristics 
        (*array[layer_index][longitude][lattitude]).CELL.explored = TRUE; //indicating that the cell is explored
        (*array[layer_index][longitude][lattitude]).CELL.symb = symbol; // Update the Cell

        // Feed the CUP data in the Cell
        (*array[layer_index][longitude][lattitude]).CELL.CUP_y = y; 
        (*array[layer_index][longitude][lattitude]).CELL.CUP_x = x;

        // Update the Layer Number
        (*array[layer_index][longitude][lattitude]).CELL.level = cur_layer;


        // Creating the Temporary Variables to read the file 
        RECORD temp_header; // For the  Header 
        RECORD reused_record; // reused record (used from the head of the deleted list)

        // Moving to the Header
        fseek(file_pointer, START_OF_FILE, SEEK_SET);
        //Reading the Header from the file 
        fread(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        // Variable to store The Head of the Deleted list 
        int head_deleted;
        head_deleted = temp_header.HEADER.deleted_cell_number;

        // If the header list is empty we would store to the next available record 
        // Then we would need to update the available record 
        if (head_deleted < START_OF_FILE) {

            // Storing the Current Record number
            (*array[layer_index][longitude][lattitude]).CELL.Cur_record = avail_record;
            Last_Record = avail_record; 
            //Increment the Available record number 
            avail_record++;
            
            //Marking the next record as the next avaialble record 
            (*array[layer_index][longitude][lattitude]).CELL.Next_record = avail_record;

            // Also after every move we need to make change to the header
            // We will be adding incremented value of avail_record to the Header
            temp_header.HEADER.next_available = avail_record; // setting the avail_record to the header
            fseek(file_pointer, START_OF_FILE, SEEK_SET); // move to the header
            fwrite(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer); // Writing the updated header to the file
            
        }
        
        // If there are any deleted Record then we would \
           first add to that first \
           For our use to test the SoftWare [option 1: use the head (118)]
        else {

            // Creating the temp variables to help us navigate the file 
            int next;
            RECORD first_active;

            // Setting the current_record to the deleted list head (reusing the record)  
            (*array[layer_index][longitude][lattitude]).CELL.Cur_record = head_deleted; 
            Last_Record = head_deleted; // Setting it to where the last record was written 


            fseek(file_pointer, head_deleted * sizeof(RECORD), SEEK_SET); // jumping to the deleted record 
            fread(&reused_record, sizeof(RECORD), 1, file_pointer);
            next = reused_record.CELL.Next_record; // reusing the deleted record
            fseek(file_pointer, 0, SEEK_SET);//  jumping to the header
            temp_header.HEADER.deleted_cell_number = next;
            fwrite(&temp_header, sizeof(RECORD), 1, file_pointer); // changing the header to the next item in the delted list 

            if (next < 0) { // we have reached the end of the deleted linked list 
                (*array[layer_index][longitude][lattitude]).CELL.Next_record = avail_record;
                // not incrementing avail record as we have reused it 
            }
            else {
                (*array[layer_index][longitude][lattitude]).CELL.Next_record = next; // setting it to the next item in the linked list 
            }
            if (layer_check[cur_layer] < 0) {
                fseek(file_pointer, (cur_layer + OFFSET_CORECTION) * sizeof(RECORD), SEEK_SET);
                RECORD temp;
                temp.CELL.Next_record = (*array[layer_index][longitude][lattitude]).CELL.Cur_record;
                fwrite(&temp, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                layer_check[cur_layer] = 1; // layer's linked list was empty

            }
            else {
                fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET); // move to get to the first active cell of the layer
                fread(&first_active, sizeof(RECORD), 1, file_pointer);
                int travel;
                travel = first_active.CELL.Next_record;
                RECORD temp_record; 
                while (travel > FALSE) {
                    
                    // move to the cyrrent record and read it from the file 
                    fseek(file_pointer, travel * sizeof(RECORD), SEEK_SET);
                    fread(&temp_record, sizeof(RECORD), 1, file_pointer);

                    // when we find the record linked to the available record 
                    // we will change it to point to the reused record
                    if (temp_record.CELL.Next_record == avail_record) {
                        temp_record.CELL.Next_record = (*array[layer_index][longitude][lattitude]).CELL.Cur_record;
                        // update this in the file
                        fseek(file_pointer, travel * sizeof(RECORD), SEEK_SET);
                        fwrite(&temp_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                        next = END; // to exit the loop
                    }
                    else {
                        travel = temp_record.CELL.Next_record;
                    }
                    
                }
            }
            



        }

        // set cell.current_record to head(118) 
        // then change the head to next item (119/-1)
        
        // if the next item to the head (118) is lets say -1 (end of list)
                 // then set cell.next_record = avail_record;
                 // avail_record++; 
        // else 
            // set cell.next_record to 119 (header.next)


           

    }
    

    if (layer_check[cur_layer] == END) {// setting the first active cell of the layer and writing it to the file
        fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
        // missing an fread here 
        RECORD temp;
        temp.CELL.Next_record = (*array[layer_index][longitude][lattitude]).CELL.Cur_record; // change to the temp variable later
        //check_file_for_record()// this function has the logic to determine what record is to be used 
        fwrite(&temp, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
        layer_check[cur_layer] = TRUE; // layer's linked list was empty
         

    }// checking if that layer is active or inactive 
    add_to_the_file(longitude, lattitude);

    return;
}


void print_character(void) { // to be added to the header file as extern

    // Making everything start at 0 for the print 
    int longitude_number = 0;
    int lattitude = 0; 
    int cell_cup_x = 0;
    int cell_cup_y = 0;
    char cell_symbol;
    /*Clearing the screen before printing the new screen*/
    clear_screen();
    EDLDM // enabling drawing MODE VERY IMPORTANT
    while (longitude_number  < LONS ) {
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
            // Reseting the lattitude value 
            lattitude = 0;
        }
    }
        
    EAM /* Enable ASCII mode again */
   
    return;
}


void shift_cell_in_file(char cha) {
    
    RECORD temp_cell; // temp cell to read the data from the file make neccassary changes and then saving it back in the cell
    // Going to the start of the cells in the file
    // change the magic number
    int itert = 101; // temp to walk through the  list 
    // avail record is the next avaialable record
    // so if the list is empty then it would be set to 101
    // and the loop will not be initiated
    while (itert < avail_record) {
        fseek(file_pointer, itert * sizeof(RECORD), SEEK_SET);
        fread(&temp_cell, sizeof(RECORD), 1, file_pointer);

        if (temp_cell.CELL.explored == TRUE) {
            temp_cell.CELL.CUP_y += de_y[cha - 'A']; // need to change the 'A' (magic number)
            temp_cell.CELL.CUP_x += de_x[cha - 'A'];
            fseek(file_pointer, itert * sizeof(RECORD), SEEK_SET);
            fwrite(&temp_cell, sizeof(RECORD), 1, file_pointer);
        }

        itert++;
    }
}

void shift_screen(char cha) { // CTRL + cha
    int longitude_number = 0;
    int i = 0;
    int lattitude = 0;
    while (i < LAYERS ) {
        if (array[i] != NULL && array[i][longitude_number] != NULL &&  // checking if the cell exists
            array[i][longitude_number][lattitude] != NULL &&           // and is explored 
            (*array[i][longitude_number][lattitude]).CELL.explored == TRUE) {

            // update the cup coord
            (*array[i][longitude_number][lattitude]).CELL.CUP_y += de_y[cha - 'A'];
            (*array[i][longitude_number][lattitude]).CELL.CUP_x += de_x[cha - 'A'];
            //array[cur_layer][longitude_number][lattitude].CUP_y += 1; // plus 1 as the screen coordinates are weird, going down increments them by one
            // coordinates have been shifted, ready to print

        }
        lattitude++;
        if (lattitude == LATS) {
            longitude_number++;
            lattitude = 0;
        }
        if (longitude_number == LONS) {
            i++;
            longitude_number = 0;
        }
    }

    print_character();
    shift_cell_in_file(cha);
}




int check_within_map_bounds(void) {

    int lattitude = convert_current_to_index(cur_y);
    int longitude = convert_current_to_index(cur_x);

    if (lattitude < 0 || lattitude > LATS - 1 || longitude > LONS - 1 || longitude < 0) { // If the coordinates are outside the map we dont want to put anything on screen, nor store the data and set the coordinates back to the acceptable ones

        return END;
    }
    else {
        return TRUE;
    }
}

void delete_cell() {
    // dont need to do it here if there is nothing there. 
    /*CUP(mylice.x, mylice.y)
    _putch(' ');*/
    int x = convert_current_to_index(cur_x);
    int y = convert_current_to_index(cur_y);
    int cur_record;
    int next_record;

    if (array[layer_index] != NULL && // Checking if the file exists or not 
        array[layer_index][x] != NULL &&
        array[layer_index][x][y] != NULL &&
        (*array[layer_index][x][y]).CELL.explored == TRUE) {  //Only deleting explored cell


        cur_record = (*array[layer_index][x][y]).CELL.Cur_record; // the current record is the one being deleted 
        next_record = (*array[layer_index][x][y]).CELL.Next_record; 
        delete_file_operations(cur_record, next_record); // This function goes and performs the necessary file operations required to break links/establish links

        (*array[layer_index][x][y]).CELL.symb = NUL; // the cell has been deleted now 
        (*array[layer_index][x][y]).CELL.explored = FALSE; // mark it unexplored 
        (*array[layer_index][x][y]).CELL.Bgcolor = FALSE;
        // Move to the place from where we are deletin
        CUP(mylice.x, mylice.y)
        // Place a space there 
        _putch(' ');
        return;

    }
}




// add a definition in header too for this function
// This function does two things, a. Break the link in available record list; b.Add an entry to the deleted list 
// b. special case is encountered in part b. if the list is empty to begin with 




void delete_file_operations(int current, int next_cell_record) {

    // iinitilaizing the temp RECORD tgo make sure that ther is no errors 
    RECORD layer_record = { 0 };
    RECORD first_active = { 0 };
    RECORD previous_record = { 0 };
    RECORD deleted_record = { 0 };
    int first_active_record;

    // Jump to the first active cell of the layer
    fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
    fread(&layer_record, sizeof(RECORD), 1, file_pointer);

    first_active_record = layer_record.CELL.Next_record;
    int next = first_active_record;
    // deleting the head of the linked list (edge case, removing the first active cell of a layer)
    if (next == current) { 
        // moove to the Record 
        fseek(file_pointer, next * sizeof(RECORD), SEEK_SET);
        fread(&previous_record, sizeof(RECORD), ELEMENT_COUNT , file_pointer);

        // setting the layer head to the next one which would be -1 
        layer_record.CELL.Next_record = previous_record.CELL.Next_record; 

        // move to the head of the list 
        fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET);
        fwrite(&layer_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        // making the next = -1 so that it doesnt enter the while loop below 
        next = END;
    }
    while (next > 0) {
        
        // move to the next record 
        // to find the cell pointing to the cell being deleted 
        fseek(file_pointer, next * sizeof(RECORD), SEEK_SET);
        fread(&previous_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        // Cell being deleted found 
        if (previous_record.CELL.Next_record == current) {
            // Break the link
            previous_record.CELL.Next_record = next_cell_record;

            // update it in the file 
            fseek(file_pointer, next * sizeof(RECORD), SEEK_SET);
            fwrite(&previous_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

            
            next = END; // Exit the loop with negative one 
        }
        else {
            next = previous_record.CELL.Next_record;
        }
    }

    // Update the header with the deleted record
    RECORD temp_header = { 0 };
    fseek(file_pointer, START_OF_FILE, SEEK_SET);
    fread(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

    int head_deleted = temp_header.HEADER.deleted_cell_number;

    // if the deleted list is empty 
    // then we would set the deleted record ads the head of the lis t
    // then we would need to make sure that the deleted reccord points to -1
    // this will mark the end of the delted list 
    if (head_deleted < 0) {
        // updating the header
        temp_header.HEADER.deleted_cell_number = current;
        fseek(file_pointer, START_OF_FILE, SEEK_SET);
        fwrite(&temp_header, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        // updating the record in the file (Delted Record )
        fseek(file_pointer, current * sizeof(RECORD), SEEK_SET);
        deleted_record.CELL.Next_record = END;
        deleted_record.CELL.Cur_record = current;
        fwrite(&deleted_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    }
    // If the delted list is not empty
    // We would need to travel the list and find the end  of the list and then
    // make it point to the current cell and then make the curerent cell point to -1
    else {
        // Traverse and insert into the deleted list
        int next_item = head_deleted;
        while (next_item > 0) {
            fseek(file_pointer, next_item * sizeof(RECORD), SEEK_SET);
            fread(&previous_record, sizeof(RECORD), 1, file_pointer);

            // End Record found 
            if (previous_record.CELL.Next_record == END) {
                // update it to point to the current record 
                previous_record.CELL.Next_record = current;
                fseek(file_pointer, next_item * sizeof(RECORD), SEEK_SET);
                fwrite(&previous_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

                // make the current record the end of the list 
                fseek(file_pointer, current * sizeof(RECORD), SEEK_SET);
                deleted_record.CELL.Next_record = END;
                deleted_record.CELL.Cur_record = current;
                fwrite(&deleted_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
                next_item = END; // Making sure to Exit loop
            }
            else {
                // then keep moving forward in the list
                next_item = previous_record.CELL.Next_record;
            }
        }
    }
}



 
