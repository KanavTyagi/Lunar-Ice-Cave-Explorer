/*
 - Cursor control and drawing
 - Accepts cursor control to create the map
*/
#define _CRT_SECURE_NO_WARNINGS

#include "VT100.h"
#include "Screen.h"
#include "Robot.h"
#include "map.h"
#include "file_structure.h"
#include "layer.h"
HANDLE scrout;	/* Output stream */
HANDLE kbin;	/* Input stream */

/// <summary>
/// The state is defined as: 
/// 1 : for drawing mode
/// 0 : for cursor mode
/// change it 0 here to change the start 
/// </summary>
int state = 1;
FILE* file_pointer = NULL;

layer_access[layers] = { 0,1 };

layer_index = FALSE; // In layeer 0 
// Global flag to indicate if ice has been found




void terminate(char* msg)
{
	/* Fatal error detected - terminate */
	printf("Error: %s\n", msg);
	(void)getchar();
	exit(1);
}


main(int argc, char* argv[]) {
	char filename[FILENAME_SIZE]; // Define FILENAME_SIZE appropriately

	if (argc > 1) {
		strncpy(filename, argv[1], FILENAME_SIZE);
		filename[FILENAME_SIZE - 1] = '\0'; // Ensure null termination
	}
	else {
		printf("Drag and drop the file here or enter the file name: ");
		if (scanf("%s", filename) != 1) {
			printf("Failed to read the filename.\n");
			exit(EXIT_FAILURE);
		}
	}

	file_pointer = file_open(file_pointer, filename);

	if (!file_pointer) {
		perror("Failed to open file");
		exit(EXIT_FAILURE);
	}

	/*
	 - Setup Main screen based on window size
	 - initialize screen and robot and mao
	 - run robot until Exit key sequence detected that is END key while in cursor mode
	*/
	long outmode, inmode;
	// initializing the file pointer 


	/* Get input and output handles: */
	if ((scrout = GetStdHandle(STD_OUTPUT_HANDLE)) == INVALID_HANDLE_VALUE)
		terminate("Can't open output");

	if ((kbin = GetStdHandle(STD_INPUT_HANDLE)) == INVALID_HANDLE_VALUE)
		terminate("Can't open input");

	/* Set terminal mode for screen input: */
	if (!GetConsoleMode(scrout, &outmode))
		terminate("Can't get old console mode");

	outmode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	if (!SetConsoleMode(scrout, outmode))
		terminate("Can't set console mode");

	/* Set terminal mode for screen input: */
	if (!GetConsoleMode(kbin, &inmode))
		terminate("Can't get old console mode");

	inmode |= ENABLE_VIRTUAL_TERMINAL_INPUT;
	if (!SetConsoleMode(kbin, inmode))
		terminate("Can't set console mode");

	/* Switch to VT-100 mode */

	screen_init();
	initialize_map();
	initialize_Lice(); 

	/* Enable robot */
	robot_init();
	Licer_init();

	/* Enable keypad escape sequence */
	//KPNM

		/* Check robot for movement */
		 // Start the recursive exploration

	// Start the recursive exploration
	int ice_found = Licer_move();

	if (ice_found == TRUE) {
		print_msg("Ice has been successfully found!");
		printf(" at LAT: %d LONG: %d LAYER: %d", ICE_X, ICE_Y, ICE_LAYER);
		(void)_getch();
	}
	else {
		if (battery_status < 0) {
			CUP(1, 1);

			char* mes = "Battery Dead Licer Dead Sad Robo Noise";
			printf(CSI "%dm", BGBLACK);
			/*printf(CSI "%dm;%dm%s", BGWHITE, FGRED, mes);

			printf(CSI "0m"); */
			printf(CSI "%dm", BGWHITE);   // Set background color
			printf(CSI "%dm", FGRED);     // Set foreground color
			printf("%s", mes);            // Print the message
			printf(CSI "0m");             // Reset colors
			(void)_getch();

			
		}
		else if (radiation_status < FALSE) {
			CUP(1, 1);

			char* mes = "Radiation Killed You!!!! X __ X Sad Robo Noise";

			printf(CSI "%dm", BGBLACK);
			/*printf(CSI "%dm;%dm%s", BGWHITE, FGRED, mes);

			printf(CSI "0m"); */
			printf(CSI "%dm", BGWHITE);   // Set background color
			printf(CSI "%dm", FGRED);     // Set foreground color
			printf("%s", mes);            // Print the message
			printf(CSI "0m");             // Reset colors


			(void)_getch();
		}
		else {
			print_msg("Ice was not found.");
			
		}
		(void)_getch();
	}
	KPNM

	print_msg("Done!");
	RECORD layer_record;
	if (fseek(file_pointer, (cur_layer + 1) * sizeof(RECORD), SEEK_SET) != 0) {
		perror("Error seeking to next record");
		return;
	}
	if (fread(&layer_record, sizeof(RECORD), 1, file_pointer) != 1) {
		perror("Error writing previous record");
		return;
	}

	fclose(file_pointer);
	free(*array);


	(void)getchar();

}
