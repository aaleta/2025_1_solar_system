#include "head.h"

int main() {
    double time;
    Particle p[N_PARTICLES];
    int system_id, success;    
    Parameters parameters;

    // Set-up
    time = 0;
    system_id = 2;

    success = loadParameters(system_id, &parameters);
    success = loadInitialConditions(system_id, p);

    if(success == -1) {
        printf("Error loading the data");
        exit(EXIT_FAILURE);
    }

    // Evolution
    resetFile(parameters, p);
    while(time < parameters.t_max) {
        printf("Time: %lf\n", time);

        evolutionVerlet(parameters, p);

        time += parameters.h;

        if((int)time % parameters.skip_days_output == 0)
            writeEvolution(parameters, p, time);
    }

    return 0;
}