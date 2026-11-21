#pragma once
// create a structure header
// create a union record
// And declaring the neccassary globals
// and the function to enable the file reading and writing 




#include "map.h"
#include <stdbool.h>
#define FILENAME_SIZE 256 // To read the file name 
#define Seek_SET 0 // To set the refrence for the fseek position
#define START_OF_FILE 0 // Mark the start of the file 
#define ELEMENT_COUNT 1 // We would always need to read one record ata time from the file
#define END -1 // We are using -1 as the end of the lists we created in the file  


#define OFFSET_CORECTION 1 // To help us reach the header of the layers 
#define START_LAYER_DATA 101 // This is the first available record 
#define DIRECTIONS 4 // the 4 directions we can check 

#define INIT 0 // to mark iniiale values

// Global variable to keep track of the first available record in the file 
extern int avail_record;



// Making the File Pointer a global variable 
extern FILE* file_pointer;


// Header strcuture for the
struct header {
	int deleted_cell_number;
	int next_available;
};

typedef struct header HEADER;


// Defining a union so that everrytime we read from the file we need
// to make sure that each record has the same size so that we can easily walk through the file

union record {
	struct header HEADER;
	struct cell CELL;
};

typedef union record RECORD;
// Global array for reading the layer data
RECORD*** array[LAYERS];


// Need to make it dynamic later 
RECORD*** LICER_array[3]; 

// functions declaration
extern FILE* file_open(FILE* file_pointer, char* name_file);
extern void file_init(FILE* file_pointer);
extern void read_layer_status(FILE* file_pointer);
extern int file_exists(char* filename);
extern void file_debug(FILE* file_pointer);
extern void add_to_the_file(int lon, int lat);
extern void read_the_file(FILE* file_p); 
extern void end_task(void);
extern void initialize_Lice(void);
