#define _CRT_SECURE_NO_WARNINGS


/* 1. file_exists: Checks if a given file exists by attempting to open it in read mode.
 * 2. file_open: Handles opening a file, initializing it if it doesn't exist, and reading
      its content if it does.
 * 3. file_init: Initializes a new file by setting up a header record and empty layer records.
 * 4. read_layer_status: Reads the status of layers from a file and updates an array to track the active cells in each layer.
 * 5. add_to_the_file: Writes a specified cell's data to its corresponding position in the file.
 * 6. file_debug: Prints out debug information about the file structure, specifically the header and cell records.
 * 7. end_task: Marks the last active cell in a task as the end by setting its `Next_record` field to -1.
 * 8. read_the_file: Reads data from the file into a structured array, initializing any necessary data structures along the way.
 */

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
// Global variable to keep track of the avialable record number 
// to save to the file

avail_record = START_LAYER_DATA;

Last_Record = START_LAYER_DATA; // setting it to 101 as this will chnage whenever we move;



int file_exists(char* filename) {
    FILE* file = fopen(filename, "r");  // Try to open the file in read mode
    if (file != NULL) {
        fclose(file);  // Close the file if it exists
        return TRUE;      // File exists
    }
    return FALSE;          // File does not exist
}

FILE* file_open(FILE*file_pointer)
{
    // opening a alternatiuve screen so that we dont have to erase the screen when we start drawing the map 
	printf(CSI "?1049h");
	char filename[FILENAME_SIZE] = {0}; //initializing to avoid warnings

	/* Set file access mode */
	_set_fmode(_O_BINARY);


    // Prompt the user for the filename
    printf("Enter the file name: ");
    scanf_s("%s", filename, FILENAME_SIZE); // Read in the file name 
    if (!file_exists(filename)) {
        // Open the file in "w+" mode if it does not exist 
        file_pointer = fopen(filename, "w+");

        // only call this if the file doesnt exist adn is not initialized
        file_init(file_pointer);
    }
    else {

        // Open the file in "r+" mode
        file_pointer = fopen(filename, "r+");
        read_the_file(file_pointer);
    }
    // function needs to be called regardless of file exists or not 
    // This will initialize the layer check array making sure
    // The active layers are known 
    read_layer_status(file_pointer);
    
    
    if (file_pointer == NULL) {
        // If the file cannot be opened, print an error message and return NULL
        perror("Error opening file");

        /* Back to Main screen */
        printf(CSI "?1049l");
        return NULL;
    }
    /* Back to Main screen */
    printf(CSI "?1049l");

    // Return the file pointer if successful
    return file_pointer;
    	
}


void file_init(FILE* file_pointer) {

    // Create a RECORD  to represent the header of the file
    RECORD Head;

    // Initialize the 'deleted_cell_number' in the header to -1, indicating no deletions initially
    Head.HEADER.deleted_cell_number = END;

    // Set the 'next_available' field in the header to 'avail_record', pointing to the first available record
    Head.HEADER.next_available = avail_record;

    // Move the file pointer to the beginning of the file (offset 0)
    fseek(file_pointer, START_OF_FILE, SEEK_SET);

    // Write the 'Head' record to the file
    fwrite(&Head, sizeof(RECORD), ELEMENT_COUNT, file_pointer);


    // Create a RECORD structure named 'layer_record' to initialize layer records
    RECORD layer_record;

    // Initialize the 'Next_record' field in the CELL structure of 'layer_record' to -1
    // This indicates that there is no subsequent record linked
    layer_record.CELL.Next_record = END;

    // Loop through each layer index from 1(layer 0) to 100(layer 99) inclusive
    for (int record_index = 1; record_index <= LAYER_NUMBER; record_index++) {
        // Move the file pointer to the position of the current layer record
        // Each RECORD is sized 'sizeof(RECORD)', so multiply by 'record_index' to get the correct offset
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);

        // Write the 'layer_record' to the file at the current position
        fwrite(&layer_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    }

   
    initialize_layer_check(); // initializing the layer check array

    // Read the current status of all layers from the file
    // 

    //debug here to chek if the data is being written properly or not 
    // file_debug(file_pointer);

    // Exit the function
    return;

}



/// <summary>
/// This function is going to read the file
/// and read the active cell number into the 
/// Layer Check array(-1 for unexplored layer)
/// </summary>
void read_layer_status(FILE* file_pointer) {
    // Declare a RECORD structure to temporarily hold each layer's data
    RECORD layer_record;

    // Loop through each layer index from 1 to LAYER_NUMBER inclusive
    for (int record_index = OFFSET_CORECTION; record_index <= LAYER_NUMBER; record_index++) {

        // Move the file pointer to the position of the current layer record
        // Each RECORD is sized 'sizeof(RECORD)', so multiply by 'record_index' to get the correct byte offset
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);

        // Read the layer_record from the file
        fread(&layer_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);

        // Update the layer_check array with the Next_record value from the current layer_record
        // This indicates the active cell number for the corresponding layer
        // If the layer is unexplored, Next_record is set to -1 
        layer_check[record_index - OFFSET_CORECTION] = layer_record.CELL.Next_record;
    }
    return; 
}


void add_to_the_file(int lon , int lat) {
    //RECORD cell_record;

    // Write the current cell to the file
    fseek(file_pointer, (*array[layer_index][lon][lat]).CELL.Cur_record * sizeof(RECORD), SEEK_SET);
    fwrite(array[layer_index][lon][lat], sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    return;
}

void file_debug(FILE* file_pointer) {
    RECORD hrec;
    printf(CSI "?1049h");
    fseek(file_pointer, START_OF_FILE, SEEK_SET);
    fread(&hrec, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
    CUP(1,1)
    printf("First deleted : %d First avail : %d\n", hrec.HEADER.deleted_cell_number, hrec.HEADER.next_available);
    RECORD layer_record;
    RECORD cell_record;

    /*for (int record_index = 1; record_index <= 100; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fread(&layer_record, sizeof(RECORD), 1, file_pointer);
        printf("First available cell for layer %d is %d \n", record_index - 1, layer_record.CELL.Next_record);
    }*/
    //origianal
    for (int record_index = START_LAYER_DATA; record_index < avail_record; record_index++) {
        fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET);
        fread(&cell_record, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
        printf("%d : Cell_record: %d  Cell_next: %d  Cell_symbol: %c layer number : %d\n", record_index , cell_record.CELL.Cur_record, cell_record.CELL.Next_record, cell_record.CELL.symb, cell_record.CELL.level);
    }

   /* for (int record_index = 101; record_index < 10; record_index++) {
        if (fseek(file_pointer, record_index * sizeof(RECORD), SEEK_SET) == 0) {

            fread(&cell_record, sizeof(RECORD), 1, file_pointer);
            printf("%d : Cell_record: %d  Cell_next: %d  Cell_symbol: %c layer number : %d\n", record_index, cell_record.CELL.Cur_record, cell_record.CELL.Next_record, cell_record.CELL.symb, cell_record.CELL.level);
        }
    }*/
    printf("%d", hrec.HEADER.next_available);
    (void)_getch();
    printf(CSI "?1049l");
   
    return;
}



// This function finalizes a task by marking the last active cell point to -1 indicating the end .
// Specifically, it sets the `Next_record` of the previous cell (determined by `prev_x` and `prev_y`) to `END`.
void end_task(void) {

    // Declare a temporary RECORD structure to hold the overridden record data
    RECORD temp_overide_rec;

    fseek(file_pointer, Last_Record * sizeof(RECORD), SEEK_SET); 
    fread(&temp_overide_rec, sizeof(RECORD), ELEMENT_COUNT, file_pointer); 
    // Convert the previous x-coordinate to its corresponding index
    // This likely translates a screen or logical position to an array index
    int lon = convert_current_to_index(temp_overide_rec.CELL.x_coord);

    // Convert the previous y-coordinate to its corresponding index
    int lat = convert_current_to_index(temp_overide_rec.CELL.y_coord);

    // Retrieve the record number of the current cell from the multi-dimensional array
    // `array` is indexed by `layer_index`, `lon`, and `lat` to access the specific cell
    // `CELL.Cur_record` holds the record number associated with this cell
    int record_number = (*array[layer_index][lon][lat]).CELL.Cur_record;

    // Set the `Next_record` field of the current cell to `END`
    // This effectively marks the cell as the end of a linked list
    (*array[layer_index][lon][lat]).CELL.Next_record = END;

    // Assign the modified cell data to the temporary override record
    // This prepares the updated record for writing back to the file
    temp_overide_rec = (*array[layer_index][lon][lat]);

    // Move the file pointer to the position of the target record in the file
    // `record_number * sizeof(RECORD)` calculates the byte offset for the specific record
    fseek(file_pointer, Last_Record * sizeof(RECORD), SEEK_SET);

    // Write the updated record back to the file
    // This persists the change made to `Next_record`, marking the cell as inactive
    fwrite(&temp_overide_rec, sizeof(RECORD), ELEMENT_COUNT, file_pointer);
}

void read_the_file(FILE* file_p) {

    // We need to populate teh array while allocating the space for it 
    // set iterate_index from 1 to 100 
    // layer_index = iterate_index - 1
    // in a loop, jump to iterate_index's first active
        // if its -1 do nothing 
        // if its not 1, populate array using the code we already have in T6
        // update the iterate index

    // first need a loop to walk through the layer header 

    RECORD temp_layer_rec;
    RECORD temp_layer_record = { 0 };
    // The layer 0 saved at record 1 
    for (int iterate_index = 1; iterate_index <= LAYERS; iterate_index++) {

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

                layer_index = iterate_index - 1;// getting the layer index 
                cur_layer = layer_index; // needed for the intitalize funct kj
                int lon_index = convert_current_to_index(temp_cell_record.CELL.x_coord); // The x index (converting from the longitude number) 
                int lat_index = convert_current_to_index(temp_cell_record.CELL.y_coord); // The y index (converting from the lattitude number)

                // initalize map  need the cur x adn cur y to travel 


                if (array[layer_index] == NULL) {
                    array[layer_index] = malloc(LATS * sizeof(RECORD**));
                    for (int j = FALSE; j < LATS; j++) {
                        array[layer_index][j] = NULL;
                    }
                }

                // Allocate longitude if not already allocated
                if (array[layer_index][lon_index] == NULL) {
                    array[layer_index][lon_index] = malloc(LONS * sizeof(RECORD*));
                    for (int k = 0; k < LONS; k++) {
                        array[layer_index][lon_index][k] = NULL;
                    }
                }
               /* CUP(1, 1)
                    printf("  current record  : %d", temp_cell_record.CELL.Cur_record);
                (void)_getch();*/
                array[layer_index][lon_index][lat_index] = malloc(sizeof(RECORD));

                (*array[layer_index][lon_index][lat_index]) = temp_cell_record;
                
                next_value = temp_cell_record.CELL.Next_record;



            }
        }
    }

    print_character();
    //(void)getchar();

    // Resting so we start at origin 
    // Which is giuven to us to be 0,0
    cur_x = 0;
    cur_y = 0; 
    // Need to reset the layer index to 0 
    // Because when we start the program we need it to start at layer 0
    // Need to do the same with cur_layer
    layer_index = 0;
    cur_layer = 0; 

    RECORD tempor_Header; 
    //Move to the head
    fseek(file_p, START_OF_FILE, SEEK_SET);
    fread(&tempor_Header, sizeof(RECORD), ELEMENT_COUNT, file_p);
   /* printf("%d first available ", tempor_Header.HEADER.next_available);*/
    avail_record = tempor_Header.HEADER.next_available;
   // (void)_getch(); 

    
    // We find the end of the current layer which is layer 0 
    // When we do find it we need to check if there is anything in the delted list 
    // if there is, we make sure that the last record of layer 0 points to the head of the delted list 
    // else if there is nothing, we make sure it points to the available record (in the header)

    //RECORD temp_layer_record = { 0 };
    fseek(file_p, 1 * sizeof(RECORD), SEEK_SET); // going to the record for layer 0
    fread(&temp_layer_record, sizeof(RECORD), ELEMENT_COUNT, file_p);
    int temp_next = temp_layer_record.CELL.Next_record; // traversing through the list  
   // printf("temporary_next: %d", temp_next);
    //(void)_getch();
    while (temp_next > FALSE) {
        fseek(file_p, temp_next * sizeof(RECORD), SEEK_SET);
        fread(&temp_layer_record, sizeof(RECORD), ELEMENT_COUNT, file_p);
        temp_next = temp_layer_record.CELL.Next_record;


    }
    // If the deleted list is empty
    if (tempor_Header.HEADER.deleted_cell_number < 0) {
        temp_layer_record.CELL.Next_record = avail_record;
    }
    // if there are deleted cells then point to them 
    else {
        temp_layer_record.CELL.Next_record = tempor_Header.HEADER.deleted_cell_number;
    }

    // Write the updated record 
    fseek(file_p, temp_layer_record.CELL.Cur_record * sizeof(RECORD), SEEK_SET);
    fwrite(&temp_layer_record, sizeof(RECORD), ELEMENT_COUNT, file_p);
    int x_in = convert_current_to_index(temp_layer_record.CELL.x_coord); // x index
    int y_in = convert_current_to_index(temp_layer_record.CELL.y_coord); // y index
    (*array[layer_index][x_in][y_in]) = temp_layer_record; // saving the updated record in pmemory to reflect the new link 


    // Need to update the avail record before we start to avoid overwriting
    return; 
}


