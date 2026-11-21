/*
 - Screen routines:
	- screen_init() - initialize screen
	- draw_object() - display symbol at col/row and save it in the map array
	- printf_msg() - display diagnostic on last row
	- Feed_Cell() - Lets user add cell Characterstics
*/

#include "vt100.h"
#include "screen.h"
#include "Robot.h"
#include "map.h"
#include "layer.h"
#include "file_structure.h"


SCREEN screen;

void print_msg(char* msg)
{

	CUP(screen.min.col, screen.max.row);
	/* Change BG colour */
	printf(CSI "%dm", BGBLACK);
	/* Erase */
	EL(screen.max.row)
		printf(CSI "%d;%dm%s", BGBLUE, FGWHITE, msg);
	printf(CSI "0m"); /* Restore FG & BG colour */
}

void screen_init()
{
	CONSOLE_SCREEN_BUFFER_INFO ScreenBufferInfo;

	/* Get new screen size */
	GetConsoleScreenBufferInfo(scrout, &ScreenBufferInfo);

	screen.min.col = 1;
	screen.min.row = 1;

	screen.max.col = ScreenBufferInfo.srWindow.Right - ScreenBufferInfo.srWindow.Left + 1; //120
	screen.max.row = ScreenBufferInfo.srWindow.Bottom - ScreenBufferInfo.srWindow.Top + 1; //120

	screen.center.col = (screen.max.col - screen.min.col) / 2; // 59
	screen.center.row = (screen.max.row - screen.min.row) / 2; // 14

#ifdef DIAG
	printf("Screen details: Max: r: %d c: %d Cent: r: %d c: %d\n",
		screen.max.row, screen.max.col, screen.center.row, screen.center.col);
	(void)getchar();
#endif

	/* Clear the screen */
	CLRSCR

		/* Resizing displays cursor - hide it */
		//printf(CSI "2SPq");
		//printf(CSI "?25l");
		//printf(CSI "1 SP q");
		//printf("\033[%1");
}

int draw_object(int col, int row, int symbol)
{
	/*
	 - Attempts to draw symbol at position col, row
	 - Returns -1 if illegal location, 0 otherwise
	*/
	int lattitude = convert_current_to_index(cur_y);
	int longitude = convert_current_to_index(cur_x);
	


	if (col <= screen.min.col || row <= screen.min.row ||
		col >= screen.max.col || row >= screen.max.row) {			
		save_character_and_position(symbol, col, row);
		return -1;

	}
		/* Outside view screen - do not draw */
	if ((*array[layer_index][longitude][lattitude]).CELL.Bgcolor != 0) {
		EDLDM; // enabling drawing MODE VERY IMPORTANT
		CUP(col, row);
		printf(CSI "%dm", (*array[layer_index][longitude][lattitude]).CELL.Bgcolor);
		//printf(CSI "%dm", BGRED);
		_putch(symbol);

		printf(CSI "%dm", BGBLACK);


		EAM /* Enable ASCII mode again */
	}
	else {
		EDLDM; // enabling drawing MODE VERY IMPORTANT
		CUP(col, row);
		_putch(symbol);
		EAM /* Enable ASCII mode again */

	}
	save_character_and_position(symbol, col, row);
	/*CUP(col, row);
	_putch(symbol);*/
	
	return 0;

}


void Feed_cell()
{
	//initialize_map();
	/*
	 - Switch to the status window (Alternate screen)
	 - Display v1 info
	 - Ask to change speed
	*/
	initialize_map(); 
	int frict = FRICTION;
	int radiat = RADIATION;
	int ritter = RITTERBARIUM;
	int ice_perc = ICE_PERCANTAGE;
	char soil_t = 'R';

	printf(CSI "?1049h");
	char val = 'n';
	char cont = 'y';
	CUP(1, 1)
		printf("In the Alternate screen\n");
	int lattitude = convert_current_to_index(cur_y);
	int longitude = convert_current_to_index(cur_x);

	if ((*array[layer_index][longitude][lattitude]).CELL.explored != 1) {
		printf("Add Cell Charactersticks (Y|N)\n");
		(void)scanf("%c", (char*)&val);
		(void)getchar();
	}
	else {
		printf("Current Charactersticks : \n");

		frict = (*array[layer_index][longitude][lattitude]).CELL.Fri;
		radiat = (*array[layer_index][longitude][lattitude]).CELL.Radi;
		ritter = (*array[layer_index][longitude][lattitude]).CELL.Ritter;
		ice_perc = (*array[layer_index][longitude][lattitude]).CELL.Ice_Perc;
		soil_t = (*array[layer_index][longitude][lattitude]).CELL.soil_type;

		printf("Friction : %2d \nRadiation Level(becquerels) : %2d \nRitterbarium : %2d \nIce Percantage : %2d \nSoil Type : %c", frict, radiat, ritter, ice_perc, soil_t);
		printf("Update Cell Charactersticks (Y|N) : ");
		val = _getch();
		printf("%c", val);
		_putch('\n');


	} while ((val == 'Y' || val == 'y') && (cont == 'Y' || cont == 'y')) {
		int choice;
		printf("Which attribute would you like to edit?\n");
		printf("1. Friction\n2. Radiation Level\n3.Ritterbarium\n4. Ice Percentage\n5. Soil Type\nEnter choice (1-5): ");
		scanf("%d", &choice);
		getchar(); // Eat CR

		switch (choice) {
		case 1:
			printf("Enter new Friction (1-9): ");
			scanf("%d", &frict);
			getchar();
			(*array[layer_index][longitude][lattitude]).CELL.Fri = frict;
			break;
		case 2:
			printf("Enter new Radiation Level (becquerels): ");
			scanf("%d", &radiat);
			getchar();
			(*array[layer_index][longitude][lattitude]).CELL.Radi = radiat;
			break;
		case 3:
			printf("Enter new Ritterbarium (0-3 corresponding to 0%, 1%, 5%, 10%): ");
			scanf("%d", &ritter);
			getchar();
			(*array[layer_index][longitude][lattitude]).CELL.Ritter = ritter;
			break;
		case 4:
			printf("Enter new Ice Percentage: ");
			scanf("%d", &ice_perc);
			getchar();
			(*array[layer_index][longitude][lattitude]).CELL.Ice_Perc = ice_perc;
			break;
		case 5:
			printf("Enter new soil type ");
			scanf("%c", &soil_t);
			getchar();
			(*array[layer_index][longitude][lattitude]).CELL.Ice_Perc = ice_perc;
			break;
		default:
			printf("Invalid choice.\n");
			break;
		}

		// Update the file with the new cell record
		RECORD temp_rec = (*array[layer_index][longitude][lattitude]);
		fseek(file_pointer, sizeof(RECORD) * (array[layer_index][longitude][lattitude]->CELL.Cur_record), SEEK_SET);
		fwrite(&temp_rec, sizeof(RECORD), 1, file_pointer);
		printf("Contents updated\n");

		// Ask if the user wants to edit another attribute
		printf("Do you want to edit another attribute? (Y|N): ");
		cont = _getch();
		printf("%c\n", cont);
	}
	printf("Press Enter to Exit");
	(void)_getch();
	/* Back to Main screen */
	printf(CSI "?1049l");

}


