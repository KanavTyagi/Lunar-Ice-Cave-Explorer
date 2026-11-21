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



extern int cur_layer; // Global to keep track of the layer we are currently in
extern int layer_index; // Global to keep track of the index of the currently active layer 

// Status of each layer 
// If explored -> more than 0 
// else -> less than 0
int layer_check[LAYER_NUMBER];

extern int layer_access[layers]; //  layers we have access to when starting the program
extern int move_state;



extern void initialize_layer_check();




