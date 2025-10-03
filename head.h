#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N_PARTICLES 10
#define STRING_LENGTH 256

typedef struct Parameters {
    double G;
    double h;
    double epsilon;
    double t_max;
    int skip_days_output;
    int system_id;
} Parameters;

typedef struct Vector3D {
    double x;
    double y;
    double z;
} Vector3D;

typedef struct Particle {
    char name[STRING_LENGTH];
    double m;
    Vector3D r;
    Vector3D v;
} Particle;


// input_output.c functions
int loadParameters(int system_id, Parameters *parameters);
int loadInitialConditions(int system_id, Particle *p);
void resetFile(Parameters parameters, Particle *p);
void writeEvolution(Parameters parameters, Particle *system, double time);

// utils.c functions
Vector3D substractVectors(Vector3D v1, Vector3D v2);
double norm(Vector3D v);
double calculateDistance(Parameters parameters, Vector3D v1, Vector3D v2);

// algorithms.c functions
void calculateForce(Parameters parameters, Particle *p, Vector3D *force);
double potentialEnergy(Parameters parameters, Particle *p);
double kineticEnergy(Particle *p);
double mechanicalEnergy(Parameters parameters, Particle *p);
void evolutionVerlet(Parameters parameters, Particle *p);