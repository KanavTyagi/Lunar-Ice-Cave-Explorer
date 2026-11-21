#pragma once 

/*
 - Layer
    - layer_up - To move up a layer i.e. from N to N - 1
    - layer_down - To move down a layer i.e. from N to N + 1
    - move_to_top - move to the top f the layer
    - move_to_bottam - move to the bottam layer
*/

#define layers 2 // The maximum number of layers that we are allowed to have in the prograqm memmory
#define MAX_LAYER 99 // the max index of the layers 

#define LAYER_NUMBER 100 // MAximum nbumber of layers we can haveb 

#define LAYER_UP -1 // To mark that the function to move up a layer has been detected  
#define LAYER_DOWN 1 // To mark that we are moving down a layer 

extern int cur_layer; // Global to keep track of the layer we are currently in
extern int layer_index; // Global to keep track of the index of the currently active layer 

// Status of each layer 
// If explored -> more than 0 
// else -> less than 0
int layer_check[LAYER_NUMBER];

extern int layer_access[layers]; //  layers we have access to when starting the program
extern int move_state; // Helps keep us track of if we have ir not moved in the current layer 


//extern void layer_up(void);
//extern void layer_down(void);
extern void move_to_top(void);
extern void move_to_bottam();
extern void initialize_layer_check();
extern void layer_permission(int record_num);
extern void update_last_active_cell(void);
extern void change_layer(int direction);


