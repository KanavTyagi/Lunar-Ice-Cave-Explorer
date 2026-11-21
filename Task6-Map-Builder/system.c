/*
 - Reads kb
 - Decides on action:
    - Robot move
    - Screen move

 - ESC sequences:
    - [ + H - home
    - [ + A|B|C|D - U, D, L, R
*/

#include "VT100.h"
#include "robot.h"
#include "Screen.h"
#include "map.h"
#include "layer.h"
#include "file_structure.h"


int done;

/// <summary>
/// Declared here as these are local function and we dont need to use them in anyother function
/// </summary>

void handle_shift(); // handel key strokes with control sequence

void handle_movement(char ch); // handle all other key strokes 


void go_robot_go()
{   
    


    // loop control variable 
    done = FALSE;

    while (!done)
    {
        while (_kbhit() == 0); 
        char check = (char)_getch();
         
        if (check == ESCAPE && (char)_getch() == '[') // Escape sequence detected 
        {
            handle_movement((char)_getch());
        }
        else if (check == 'C' || check == 'c')
        {
            Feed_cell(); // input Cell Data
        }
    }
}

// this function will handel the main key strokes 
void handle_movement(char ch)
{  
    char gar;
    switch (ch)
    {
    case 'H': // Home key detected depending on the state choose the function that needs to be called
        state ? move_to_top() : move_to_home();
        break;
    case 'A':  // Up
    case 'B':  // Down
    case 'C':  // Right
    case 'D':  // Left
        // after checking which arrow key is pressed
        // call the function depending on the current state
        move_state = TRUE; // for the layer change thingy
        state ? robot_move(ch) : move_cursor(ch);
        break;
    case '2': // Insert Key: chaange state
        state = !state;
        break;
    case '3': // Delete Key: Delete Cell data
        delete_cell();
        break;
    case '5': // Page Up Key: move up a layer
        gar = (char)_getch();
        change_layer(-1);
        break;
    case '6':// Page Down Key: move down a layer
        gar = (char)_getch();
        change_layer(1);
        break;
    case 'F': // End Key : Either move to bottam or exit the map creation system 
        if (state == 1) {
            move_to_bottam;
        }
        else {
            end_task(); 
            done = 1;
        }
        
        break;
    case '1': // Ctrl + arrow key : shift screen 
        handle_shift();
        break;
    default:
        // ILLEGAL to have any other sequence
        break;

    }
}

//Function to handle ctrl + arrow keys

void handle_shift()
{
    char next_char = (char)_getch();
    if (next_char == ';' && (char)_getch() == '5')
    {   
        char control_char = (char)_getch();
        char temp;
        switch (control_char)
        {
        case 'A': // CTRL + UP
            temp = '^';
            break;
        case 'B': // CTRL + DOWN
            temp = '~';
            break;
        case 'C': // CTRL + RIGHT
            temp = '>';
            break;
        case 'D': // CTRL + LEFT
            temp = '<';
            break;
        default:
            // illegal to have any other character
            break;
        }
        shift_screen(control_char);
        robot_move(temp);
    }
}