#include "head.h"

/**
 * Loads the parameters of the requested system contained in
 * 
 * data/parameters_X.txt
 * 
 * where X is the number of the system (system_id, it should 
 * also be stored). If the file does not exist, the function 
 * should return -1. Otherwise, it should return 0.
 * 
 * We can assume that the order of the parameters in the input file
 * will always be the same.
*/
int loadParameters(int system_id, Parameters *parameters) {
    return 0;
}

/**
 * Loads the initial conditions of the requested system contained in
 * 
 * data/initial_conditions_X.txt
 * 
 * where X is the number of the system (system_id). If the file
 * does not exist, the function should return -1. Otherwise, it
 * should return 0.
 */

int loadInitialConditions(int system_id, Particle *p) {
    return 0;
}

/**
 * Creates a file in the results folder with the name
 * 
 * results/evolution_X.txt
 * 
 * where X should be the system_id. 
 * 
 * It also writes in text format a single line that will act as header:
 * #t sun_x sun_y sun_z mercury_x [rest of the planets] pluto_z kinetic_energy potential_energy mechanical_energy 
*/
void resetFile(Parameters parameters, Particle *p) {
}

/**
 * Appends the state of the system into the file created with resetFile(). There
 * should be N*3+4 values separated by a single whitespace in each line, following
 * the header created in the function resetFile. 
*/
void writeEvolution(Parameters parameters, Particle *p, double time) {
}