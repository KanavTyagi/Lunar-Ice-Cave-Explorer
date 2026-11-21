#define _CRT_SECURE_NO_WARNINGS

#include "file_structure.h"
#include "map.h"
#include "screen.h"
#include "VT100.h"
#include <conio.h>
#include "layer.h"
#include "robot.h"
#include "file_structure.h"
#include <string.h>
#include <fcntl.h> 


//------------------IMPORTANT--------------------
// fseek returns 0 if success
//Global variable to keep track of the avialable record number 
// to save to the file
avail_record = 101;


int file_exists(char* filename) {
    FILE* file = fopen(filename, "r");  // Try to open the file in read mode
    if (file != NULL) {
        fclose(file);  // Close the file if it exists
        return 1;      // File exists
    }
    return 0;          // File does not exist
}


// Adding it rn need to make it dynamic later 
#include <stdlib.h>  // Required for dynamic memory allocation

void initialize_Lice() {
    // Assuming layer_index, LATS, LONS are globally defined constants
    int lon = convert_current_to_index(cur_x);
    int lat = convert_current_to_index(cur_y);
    int i = cur_layer;
    // Allocate layers in LICER_array if not already allocated
    if (LICER_array[i] == NULL) {
        LICER_array[i] = malloc(LATS * sizeof(RECORD**));
        for (int j = 0; j < LATS; j++) {
            LICER_array[i][j] = NULL;
        }
    }

    // Allocate longitude if not already allocated
    if (LICER_array[i][lon] == NULL) {
        LICER_array[i][lon] = malloc(LONS * sizeof(RECORD*));
        for (int k = 0; k < LONS; k++) {
            LICER_array[i][lon][k] = NULL;
        }
    }

    // Allocate CELL at (lon, lat) if not already allocated
    if (LICER_array[i][lon][lat] == NULL) {
        LICER_array[i][lon][lat] = malloc(sizeof(RECORD));

        // Initialize the cell characteristics similar to the other array
        LICER_array[i][lon][lat]->CELL.Bgcolor = FALSE;
        LICER_array[i][lon][lat]->CELL.level = i;  // Assuming each layer corresponds to an index
        LICER_array[i][lon][lat]->CELL.Fri = FRICTION;
        LICER_array[i][lon][lat]->CELL.Ritter = RITTERBARIUM;
        LICER_array[i][lon][lat]->CELL.Radi = RADIATION;
        LICER_array[i][lon][lat]->CELL.explored = FALSE;
        LICER_array[i][lon][lat]->CELL.soil_type = 'R';
    }
}
        



/* This should work, but did not when building the release version */
// #define _CRT_SECURE_NO_WARNINGS
FILE* file_open(FILE* file_pointer, char * name_file)
{
    printf(CSI "?1049h");

    /*
     - opens or creates a file for reading and writing
     - if must_exist is TRUE, the file must exist in order to proceed
     - if must_exist is FALSE, the file must not exist in order to proceed
     - returns TRUE if successful, FALSE otherwise
    */
  

    /* Set file access mode */
    _set_fmode(_O_BINARY);

    //#
        // Prompt the user for the filename
 
    if (!file_exists(name_file)) {
        // Open the file in "a+" mode
        file_pointer = fopen(name_file, "w+");
        // only call this if the file doesnt exist adn is not initialized
        file_init(file_pointer);
    }
    else {
        // Open the file in "r+" mode if it exists
        printf("file found");
        (void)getchar();
        file_pointer = fopen(name_file, "r+");
        read_the_file(file_pointer);

    }
    // function needs to be called regardless of file exists or not 
    read_layer_status(file_pointer);


    if (file_pointer == NULL) {
        // If the file cannot be opened, print an error message and return NULL
        perror("Error opening file");
        /* Back to Main screen */
        printf(CSI "?1049l");
        return NULL;
    }
    /* Back to Main screen */

    // Return the file pointer if successful


    printf(CSI "?1049l");
    return file_pointer;

}




// function fromm task 6






void read_the_file(FILE* file_p) {
    printf("Function entered"); 
    (void)getchar(); 

    // We need to populate teh array while allocating the space for it 
    // set iterate_index from 1 to 100 
    // layer_index = iterate_index - 1
    // in a loop, jump to iterate_index's first active
        // if its -1 do nothing 
        // if its not 1, populate array using the code we already have in T6
        // update the iterate index

    // first need a loop to walk through the layer header 

    RECORD temp_layer_rec; 
    for (int iterate_index = 1; iterate_index <= 100; iterate_index++) {

        // move to the respective layer 
        fseek(file_p, iterate_index * sizeof(RECORD), SEEK_SET);
        fread(&temp_layer_rec, sizeof(RECORD), ELEMENT_COUNT, file_p);
        int next_value = temp_layer_rec.CELL.Next_record; 

        if (next_value != END) {
            
            RECORD temp_cell_record; 
            while (next_value > 0) {

                // move to the first cell Record of the layer 
                fseek(file_p, next_value * sizeof(RECORD), SEEK_SET);
                // read the Record
                fread(&temp_cell_record, sizeof(RECORD), ELEMENT_COUNT, file_p);

                int layer_index = iterate_index - 1;// getting the layer index 
                cur_layer = layer_index; // needed for the intitalize funct kj
                int lon_index = convert_current_to_index(temp_cell_record.CELL.x_coord); // The x index (converting from the longitude number) 
                int lat_index = convert_current_to_index(temp_cell_record.CELL.y_coord); // The y index (converting from the lattitude number)
                
                // initalize map  need the cur x adn cur y to travel 

                if (array[cur_layer] == NULL) {
                    array[cur_layer] = malloc(LATS * sizeof(RECORD**));
                    for (int j = 0; j < LATS; j++) {
                        array[cur_layer][j] = NULL;
                    }
                }

                // Allocate longitude if not already allocated
                if (array[cur_layer][lon_index] == NULL) {
                    array[cur_layer][lon_index] = malloc(LONS * sizeof(RECORD*));
                    for (int k = 0; k < LONS; k++) {
                        array[cur_layer][lon_index][k] = NULL;
                    }
                }
               
                array[layer_index][lon_index][lat_index] = malloc(sizeof(RECORD));

                (*array[layer_index][lon_index][lat_index]) = temp_cell_record;
                (*array[layer_index][lon_index][lat_index]).CELL.path_explored = 0; 

                // Debugg
                if ((*array[layer_index][lon_index][lat_index]).CELL.Bgcolor == BGGREEN) {
                    CUP(1, 20)
                        printf("Layer : %d , x ind : %d   y index : %d", layer_index, lon_index, lat_index); 
                    (void)_getch();
                }

                if ((*array[layer_index][lon_index][lat_index]).CELL.Bgcolor == BGRED) {
                    CUP(1, 40)
                        printf("Layer : %d , x ind : %d   y index : %d", layer_index, lon_index, lat_index);
                    (void)_getch();
                }

                //////////////////////////////////////////////
                
                // moving to then next Record
                next_value = temp_cell_record.CELL.Next_record;

                
                
            }
        }
    }
    
    CUP(1, 1)
        printf("Done reading");
    (void)_getch();
    cur_x = 0;
    cur_y = 0; 
    
    //Licer_move();   
    cur_layer = 0;
    layer_index = 0; 

    return; 
}


void file_init(FILE* file_pointer) {

    RECORD Head;
    Head.HEADER.deleted_cell_number = -1;
    Head.HEADER.next_available = avail_record;
    fseek(file_pointer, 0, SEEK_SET);
    fwrite(&Head, sizeof(RECORD), ELEMENT_COUNT, file_pointer);


    RECORD layer_record;
    layer_record.CELL.Next_record = -1;
    for (int record_index = 1; record_index <= LAYER_NUMBER; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fwrite(&layer_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    }
    initialize_layer_check(); //initialzing the layer
    read_layer_status(file_pointer);

    //file_debug(file_pointer);
    return;

}

/// <summary>
/// This function is going to read the file
/// and read the active cell number into the 
/// Layer Check array(-1 for unexplored layer)
/// </summary>
void read_layer_status(FILE* file_pointer) {
    RECORD layer_record;
    for (int record_index = 1; record_index <= LAYER_NUMBER; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fread(&layer_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
        layer_check[record_index - 1] = layer_record.CELL.Next_record;

    }

}

void add_to_the_file(int lon, int lat) {
    //RECORD cell_record;

    // Write the current cell to the file
    fseek(file_pointer, (*array[layer_index][lon][lat]).CELL.Cur_record * sizeof(RECORD), SEEK_SET);
    fwrite(array[layer_index][lon][lat], sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    return;
}

void file_debug(FILE* file_pointer) {
    RECORD hrec;
    printf(CSI "?1049h");
    fseek(file_pointer, 0, SEEK_SET);
    fread(&hrec, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    CUP(1, 1)
        printf("First deleted : %d First avail : %d\n", hrec.HEADER.deleted_cell_number, hrec.HEADER.next_available);
    RECORD layer_record;
    RECORD cell_record;

    /*for (int record_index = 1; record_index <= 100; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fread(&layer_record, sizeof(RECORD), 1, file_pointer);
        printf("First available cell for layer %d is %d \n", record_index - 1, layer_record.CELL.Next_record);
    }*/
    //origianal
    for (int record_index = 101; record_index < avail_record; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fread(&cell_record, sizeof(RECORD), 1, file_pointer);
        printf("%d : Cell_record: %d  Cell_next: %d  Cell_symbol: %c layer number : %d\n", record_index, cell_record.CELL.Cur_record, cell_record.CELL.Next_record, cell_record.CELL.symb, cell_record.CELL.level);
    }

    /* for (int record_index = 101; record_index < 10; record_index++) {
         if (fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET) == 0) {

             fread(&cell_record, sizeof(RECORD), 1, file_pointer);
             printf("%d : Cell_record: %d  Cell_next: %d  Cell_symbol: %c layer number : %d\n", record_index, cell_record.CELL.Cur_record, cell_record.CELL.Next_record, cell_record.CELL.symb, cell_record.CELL.level);
         }
     }*/
    printf("%d", avail_record);
    (void)_getch();
    printf(CSI "?1049l");

    return;
}

void end_task(void) {
    // need to set the last active cell to -1 
    // that would be the prev x adn prev y  cells

    RECORD temp_overide_rec;
    int lon = convert_current_to_index(prev_x);
    int lat = convert_current_to_index(prev_y);

    int record_number = (*array[layer_index][lon][lat]).CELL.Cur_record;
    (*array[layer_index][lon][lat]).CELL.Next_record = END;
    temp_overide_rec = (*array[layer_index][lon][lat]);
    fseek(file_pointer, record_number * sizeof(RECORD), SEEK_SET);
    fwrite(&temp_overide_rec, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    

    return; 
}