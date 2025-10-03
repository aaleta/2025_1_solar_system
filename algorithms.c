#include "head.h"

/**
 * Calculates the total force on each particle and stores it in the array force
 */
void calculateForce(Parameters parameters, Particle *p, Vector3D *force) {
}

/**
 * Calculates de potential energy of the system
*/
double potentialEnergy(Parameters parameters, Particle *p) {
    return 0;
}

/**
 * Calculates the kinetic energy of the system
*/
double kineticEnergy(Particle *p) {
    return 0;
}

/**
 * Calculates the mechanical energy of the system
*/
double mechanicalEnergy(Parameters parameters, Particle *p) {
    return 0;
}

/**
 * Updates the value of the position and the velocity using Verlet's algorithm (one step)
 */
void evolutionVerlet(Parameters parameters, Particle *p) {
}