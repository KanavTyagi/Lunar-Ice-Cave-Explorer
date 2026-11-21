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
#define START_SYM	'*'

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




void print_stats(void) {
	// Moving to the second last row of the scrrenn in order to make sure that we dont interupt the map
	CUP((screen.min.col), screen.max.row - 1);

	// Change the colour 
	printf(CSI "%dm", BGBLACK);
	char* mes = "The battery is : "; 
	printf(CSI "%d;%dm%s %.2f", BGGREEN, FGRED, mes, Licer.battery);
	printf(CSI "0m"); /* Restore FG & BG colour */

	CUP((screen.min.col), screen.max.row - 2);

	// Change the colour 
	//printf(CSI "%dm", BGBLACK);
	mes = "The Raditation absorbed is : ";
	printf(CSI "%d;%dm%s %.2f", BGRED, FGWHITE, mes, Licer.radiation);
	printf(CSI "0m"); /* Restore FG & BG colour */

	return; 

}
