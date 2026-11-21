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
/// 1 : for drawing mode (TRUE)
/// 0 : for cursor mode (FALSE)
/// change it  here to change the start 
/// </summary>
int state = TRUE;
FILE* file_pointer = NULL;

layer_access[layers] = {0,1};

layer_index = FALSE; // In layeer 0 

void terminate(char* msg)
{
	/* Fatal error detected - terminate */
	printf("Error: %s\n", msg);
	(void)getchar();
	exit(1);
}


main()
{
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

	/*screen_init();
	robot_init();
	initialize_map();*/
	file_pointer = file_open(file_pointer);
	if (file_pointer == NULL)
	{
		printf("File exists (it shouldn't) or it could not be opened\n");
		(void)getchar();
		return;
	}
	screen_init();
	robot_init();
	initialize_map();

	print_character(); 
	/* Enable robot */
	//robot_init();

	/* Enable keypad escape sequence */
	KPNM

		/* Check robot for movement */
		go_robot_go();

	file_debug(file_pointer);
	print_msg("Done!");

	(void)getchar();
	fclose(file_pointer);
	free(*array);


	(void)getchar();

}
