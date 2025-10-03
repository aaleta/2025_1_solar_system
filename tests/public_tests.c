#include "../head.h"
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define RUN_TEST(test_function) do { \
    n_test++; \
    printf("%d) ", n_test); \
    status = test_function(); \
    if(status) { \
        printf("OK\n"); \
        passed++; \
    } \
} while(0)

#define EPSILON 1e-3
#define APPROX_EQUAL(x, y) (fabs((x) - (y)) < EPSILON)

int countLines(FILE *f);

bool test_substractVectors() {
    Vector3D v1 = {1, 2, 3};
    Vector3D v2 = {4, 5, 6};
    Vector3D result;

    printf("Testing substractVectors...");

    result = substractVectors(v1, v2);
    if(result.x != -3 || result.y != -3 || result.z != -3) {
        printf("\n\tERROR: Wrong result, expected (-3, -3, -3), obtained (%.1lf, %.1lf, %.1lf)\n", result.x, result.y, result.z);
        return false;
    }

    v1.x = 0;
    v1.y = 0;
    v1.z = 0;
    result = substractVectors(v1, v2);
    if(result.x != -4 || result.y != -5 || result.z != -6) {
        printf("\n\tERROR: Wrong result, expected (-4, -5, -6), obtained (%.1lf, %.1lf, %.1lf)\n", result.x, result.y, result.z);
        return false;
    }

    return true;
}

bool test_norm() {
    Vector3D v = {1, 2, 3};
    double result;

    printf("Testing norm...");

    result = norm(v);
    if(!APPROX_EQUAL(result, sqrt(14))) {
        printf("\n\tERROR: Wrong result, expected %.1lf, obtained %.1lf\n", sqrt(14), result);
        return false;
    }

    v.x = 0;
    v.y = 0;
    v.z = 0;
    result = norm(v);
    if(result != 0) {
        printf("\n\tERROR: Wrong result, expected 0, obtained %.1lf\n", result);
        return false;
    }

    return true;
}

bool test_calculateDistance() {
    Parameters parameters = {
        .epsilon = 1e-3
    };
    Vector3D v1 = {1, 2, 3};
    Vector3D v2 = {4, 5, 6};
    double result;

    printf("Testing calculateDistance...");

    result = calculateDistance(parameters, v1, v2);
    if(!APPROX_EQUAL(result, sqrt(27))) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", sqrt(27), result);
        return false;
    }

    v1.x = 0;
    v1.y = 0;
    v1.z = 0;
    result = calculateDistance(parameters, v1, v1);
    if(!APPROX_EQUAL(result, parameters.epsilon)) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", parameters.epsilon, result);
        return false;
    }

    return true;
}

bool test_calculateForce() {
    Parameters parameters = {
        .G = 1,
        .epsilon = 1e-3
    };
    Particle p[N_PARTICLES];
    Vector3D force[N_PARTICLES];
    int test_particle;
    Vector3D test_force;

    printf("Testing calculateForce...");

    if(N_PARTICLES != 10) {
        printf("\n\tSKIPPED: This test only works for 10 particles but you have %d\n", N_PARTICLES);
        return false;
    }

    // Test x direction
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
    }

    calculateForce(parameters, p, force);

    test_particle = 0;
    test_force.x = 4.36873; test_force.y = 0; test_force.z = 0;
    if(!APPROX_EQUAL(force[test_particle].x, test_force.x) || !APPROX_EQUAL(force[test_particle].y, test_force.y) || !APPROX_EQUAL(force[test_particle].z, test_force.z)) {
        printf("\n\tERROR: Wrong result for particle %d, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_particle, test_force.x, test_force.y, test_force.z, force[test_particle].x, force[test_particle].y, force[test_particle].z);
        return false;
    }

    // Test y direction
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = 0;
        p[i].r.y = i;
        p[i].r.z = 0;
    }

    calculateForce(parameters, p, force);

    test_particle = 1;
    test_force.x = 0; test_force.y = 9.54540; test_force.z = 0;
    if(!APPROX_EQUAL(force[test_particle].x, test_force.x) || !APPROX_EQUAL(force[test_particle].y, test_force.y) || !APPROX_EQUAL(force[test_particle].z, test_force.z)) {
        printf("\n\tERROR: Wrong result for particle %d, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_particle, test_force.x, test_force.y, test_force.z, force[test_particle].x, force[test_particle].y, force[test_particle].z);
        return false;
    }

    // Test z direction
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = 0;
        p[i].r.y = 0;
        p[i].r.z = i;
    }

    calculateForce(parameters, p, force);

    test_particle = N_PARTICLES - 1;
    test_force.x = 0; test_force.y = 0; test_force.z = -125.68709;
    if(!APPROX_EQUAL(force[test_particle].x, test_force.x) || !APPROX_EQUAL(force[test_particle].y, test_force.y) || !APPROX_EQUAL(force[test_particle].z, test_force.z)) {
        printf("\n\tERROR: Wrong result for particle %d, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_particle, test_force.x, test_force.y, test_force.z, force[test_particle].x, force[test_particle].y, force[test_particle].z);
        return false;
    }    

    // Test epsilon
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = 0;
        p[i].r.y = 0;
        p[i].r.z = 0;
    }

    calculateForce(parameters, p, force);

    test_particle = 0;
    test_force.x = 0; test_force.y = 0; test_force.z = 0;
    if(!APPROX_EQUAL(force[test_particle].x, test_force.x) || !APPROX_EQUAL(force[test_particle].y, test_force.y) || !APPROX_EQUAL(force[test_particle].z, test_force.z)) {
        printf("\n\tERROR: Wrong result for particle %d, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_particle, test_force.x, test_force.y, test_force.z, force[test_particle].x, force[test_particle].y, force[test_particle].z);
        return false;
    }

    return true;
}

bool test_potentialEnergy() {
    Parameters parameters = {
        .G = 1,
        .epsilon = 1e-3
    };
    Particle p[N_PARTICLES];
    double result;
    double expected_energy;

    printf("Testing potentialEnergy...");

    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = 0;
        p[i].r.y = 0;
        p[i].r.z = 0;
    }

    result = potentialEnergy(parameters, p);

    expected_energy = 0;
    for(int i = 0; i < N_PARTICLES; i++) {
        for(int j = i + 1; j < N_PARTICLES; j++) { 
            expected_energy -= (i + 1) * (j + 1);
        }
    }
    expected_energy /= parameters.epsilon;
    
    if(!APPROX_EQUAL(result, expected_energy)) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", expected_energy, result);
        return false;
    }

    return true;
}

bool test_kineticEnergy() {
    Particle p[N_PARTICLES];
    double result;
    double expected_energy;

    printf("Testing kineticEnergy...");

    // One dimension
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = 2;
        p[i].v.x = 1;
        p[i].v.y = 0;
        p[i].v.z = 0;
    }

    result = kineticEnergy(p);

    expected_energy = N_PARTICLES;
    if(!APPROX_EQUAL(result, expected_energy)) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", expected_energy, result);
        return false;
    }

    // Multiple dimensions
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = 2;
        p[i].v.x = 2;
        p[i].v.y = 3;
        p[i].v.z = 4;
    }

    result = kineticEnergy(p);

    expected_energy = (4 + 9 + 16) * N_PARTICLES;
    if(!APPROX_EQUAL(result, expected_energy)) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", expected_energy, result);
        return false;
    }

    return true;
}

bool test_mechanicalEnergy() {
    Parameters parameters = {
        .G = 1,
        .epsilon = 1e-3
    };
    Particle p[N_PARTICLES];
    double result;
    double expected_energy;

    printf("Testing mechanicalEnergy...");

    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = 0;
        p[i].r.y = 0;
        p[i].r.z = 0;
        p[i].v.x = 1;
        p[i].v.y = 0;
        p[i].v.z = 0;
    }

    result = mechanicalEnergy(parameters, p);

    // Potential energy
    expected_energy = 0;
    for(int i = 0; i < N_PARTICLES; i++) {
        for(int j = i + 1; j < N_PARTICLES; j++) { 
            expected_energy -= (i + 1) * (j + 1);
        }
    }
    expected_energy /= parameters.epsilon;

    // Kinetic energy
    for(int i = 0; i < N_PARTICLES; i++)
        expected_energy += 0.5 * (i + 1);

    if(!APPROX_EQUAL(result, expected_energy)) {
        printf("\n\tERROR: Wrong result, expected %.4lf, obtained %.4lf\n", expected_energy, result);
        return false;
    }

    return true;
}

bool test_evolutionVerlet() {
    Parameters parameters = {
        .G = 1,
        .epsilon = 1e-3,
        .h = 0.0001
    };
    Particle p[N_PARTICLES];
    Vector3D test_position;
    double initial_energy, final_energy;

    printf("Testing evolutionVerlet...");

    // Energy conservation
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
        p[i].v.x = 1;
        p[i].v.y = 0;
        p[i].v.z = 0;
    }

    initial_energy = mechanicalEnergy(parameters, p);
    evolutionVerlet(parameters, p);
    final_energy = mechanicalEnergy(parameters, p);

    if(!APPROX_EQUAL(initial_energy, final_energy)) {
        printf("\n\tERROR: Energy is not conserved, initial %.4lf, final %.4lf\n", initial_energy, final_energy);
        return false;
    }

    // Simple step
    parameters.G = 0;
    parameters.h = 0.1;
    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
        p[i].v.x = 1;
        p[i].v.y = 1;
        p[i].v.z = 1;
    }

    test_position = p[0].r;
    evolutionVerlet(parameters, p);

    test_position.x += parameters.h; test_position.y += parameters.h; test_position.z += parameters.h;

    if(!APPROX_EQUAL(p[0].r.x, test_position.x) || 
       !APPROX_EQUAL(p[0].r.y, test_position.y) || 
       !APPROX_EQUAL(p[0].r.z, test_position.z)) {
        printf("\n\tERROR: Wrong position, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_position.x, test_position.y, test_position.z, 
                p[0].r.x, p[0].r.y, p[0].r.z);
        return false;
    }

    for(int i = 0; i < N_PARTICLES; i++) {
        p[i].m = i + 1;
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
        p[i].v.x = 2;
        p[i].v.y = 2;
        p[i].v.z = 2;
    }

    test_position = p[N_PARTICLES - 1].r;
    evolutionVerlet(parameters, p);

    test_position.x += 2 * parameters.h; test_position.y += 2 * parameters.h; test_position.z += 2 * parameters.h;
    if(!APPROX_EQUAL(p[N_PARTICLES - 1].r.x, test_position.x) || 
       !APPROX_EQUAL(p[N_PARTICLES - 1].r.y, test_position.y) || 
       !APPROX_EQUAL(p[N_PARTICLES - 1].r.z, test_position.z)) {
        printf("\n\tERROR: Wrong position, expected (%.4lf, %.4lf, %.4lf), obtained (%.4lf, %.4lf, %.4lf)\n", 
                test_position.x, test_position.y, test_position.z, 
                p[N_PARTICLES - 1].r.x, p[N_PARTICLES - 1].r.y, p[N_PARTICLES - 1].r.z);
        return false;
    }

    return true;
}

bool test_loadParameters() {
    Parameters parameters;
    Parameters test_parameters = {.G = 1.487804e-34, .h = 1, .epsilon = 0, .t_max = 366, .skip_days_output = 1, .system_id = 1};
    int system_id;
    int success;

    printf("Testing loadParameters...");

    system_id = -1;
    success = loadParameters(system_id, &parameters);
    if(success != -1) {
        printf("\n\tERROR: The system with id %d shouldn't exist\n", system_id);
        return false;
    }

    system_id = 1;
    success = loadParameters(system_id, &parameters);
    if(success == -1) {
        printf("\n\tERROR: Could not load the parameters\n");
        return false;
    }

    if(!APPROX_EQUAL(parameters.G, test_parameters.G)) {
        printf("\n\tERROR: Wrong value for G, expected %.4e, obtained %.4e\n", test_parameters.G, parameters.G);
        return false;
    }

    if(!APPROX_EQUAL(parameters.h, test_parameters.h)) {
        printf("\n\tERROR: Wrong value for h, expected %.4e, obtained %.4e\n", test_parameters.h, parameters.h);
        return false;
    }

    if(!APPROX_EQUAL(parameters.epsilon, test_parameters.epsilon)) {
        printf("\n\tERROR: Wrong value for epsilon, expected %.4e, obtained %.4e\n", test_parameters.epsilon, parameters.epsilon);
        return false;
    }

    if(!APPROX_EQUAL(parameters.t_max, test_parameters.t_max)) {
        printf("\n\tERROR: Wrong value for t_max, expected %.4e, obtained %.4e\n", test_parameters.t_max, parameters.t_max);
        return false;
    }

    if(parameters.skip_days_output != test_parameters.skip_days_output) {
        printf("\n\tERROR: Wrong value for skip_days_output, expected %d, obtained %d\n", test_parameters.skip_days_output, parameters.skip_days_output);
        return false;
    }

    if(parameters.system_id != test_parameters.system_id) {
        printf("\n\tERROR: Wrong value for system_id, expected %d, obtained %d\n", test_parameters.system_id, parameters.system_id);
        return false;
    }

    return true;
}

bool test_loadInitialConditions() {
    Particle p[N_PARTICLES];
    Particle test_particle = {.name = "sun", .m = 1.98841e+30, .r = {-5.521e-03, -4.668e-03, -1.831e-03}, .v = {7.242e-06, -2.981e-06, -1.425e-06}};
    int system_id;
    int success;

    printf("Testing loadInitialConditions...");

    system_id = -1;
    success = loadInitialConditions(system_id, p);
    if(success != -1) {
        printf("\n\tERROR: The system with id %d shouldn't exist\n", system_id);
        return false;
    }

    system_id = 1;
    success = loadInitialConditions(system_id, p);
    if(success == -1) {
        printf("\n\tERROR: Could not load the initial conditions\n");
        return false;
    }

    if(strcmp(p[0].name, test_particle.name) != 0) {
        printf("\n\tERROR: Wrong name for the first particle, expected %s, obtained %s\n", test_particle.name, p[0].name);
        return false;
    }

    if(!APPROX_EQUAL(p[0].m, test_particle.m)) {
        printf("\n\tERROR: Wrong mass for the first particle, expected %.4e, obtained %.4e\n", test_particle.m, p[0].m);
        return false;
    }

    if(!APPROX_EQUAL(p[0].r.x, test_particle.r.x) || !APPROX_EQUAL(p[0].r.y, test_particle.r.y) || !APPROX_EQUAL(p[0].r.z, test_particle.r.z)) {
        printf("\n\tERROR: Wrong position for the first particle, expected (%.4e, %.4e, %.4e), obtained (%.4e, %.4e, %.4e)\n", 
                test_particle.r.x, test_particle.r.y, test_particle.r.z, p[0].r.x, p[0].r.y, p[0].r.z);
        return false;
    }

    if(!APPROX_EQUAL(p[0].v.x, test_particle.v.x) || !APPROX_EQUAL(p[0].v.y, test_particle.v.y) || !APPROX_EQUAL(p[0].v.z, test_particle.v.z)) {
        printf("\n\tERROR: Wrong velocity for the first particle, expected (%.4e, %.4e, %.4e), obtained (%.4e, %.4e, %.4e)\n", 
                test_particle.v.x, test_particle.v.y, test_particle.v.z, p[0].v.x, p[0].v.y, p[0].v.z);
        return false;
    }

    return true;
}

bool test_resetFile() {
    Parameters parameters = { .system_id = 1 };
    Particle p[N_PARTICLES];
    char string[STRING_LENGTH];
    FILE *file;
    int n_lines;

    printf("Testing resetFile...");

    for(int i = 0; i < N_PARTICLES; i++) {
        sprintf(p[i].name, "p%d", i);
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
    }

    resetFile(parameters, p);

    sprintf(string, "results/evolution_%d.txt", parameters.system_id);
    file = fopen(string, "r");
    if(file == NULL) {
        printf("\n\tERROR: The file data/evolution.txt could not be opened\n");
        return false;
    }

    n_lines = countLines(file);
    fclose(file);

    if(n_lines != 1) {
        printf("\n\tERROR: The file should have 1 line, obtained %d\n", n_lines);
        return false;
    }

    return true;
}

bool test_writeEvolution() {
    Parameters parameters = { .system_id = 1 };
    Particle p[N_PARTICLES], test_p[N_PARTICLES];
    double time = 0;
    char string[STRING_LENGTH];
    FILE *file;
    int n_lines;

    printf("Testing writeEvolution...");

    for(int i = 0; i < N_PARTICLES; i++) {
        sprintf(p[i].name, "p%d", i);
        p[i].r.x = i;
        p[i].r.y = 0;
        p[i].r.z = 0;
        p[i].v.x = 0;
        p[i].v.y = 0;
        p[i].v.z = 0;
    }

    resetFile(parameters, p);
    writeEvolution(parameters, p, time);

    sprintf(string, "results/evolution_%d.txt", parameters.system_id);
    file = fopen(string, "r");
    if(file == NULL) {
        printf("\n\tERROR: The file data/evolution.txt could not be opened\n");
        return false;
    }

    n_lines = countLines(file);
    fclose(file);

    if(n_lines != 2) {
        printf("\n\tERROR: The file should have 2 lines, obtained %d\n", n_lines);
        return false;
    }

    sprintf(string, "results/evolution_%d.txt", parameters.system_id);
    file = fopen(string, "r");
    fgets(string, STRING_LENGTH, file);

    fscanf(file, "%lf ", &time);
    for(int i = 0; i < N_PARTICLES; i++) {
        fscanf(file, "%lf %lf %lf ", &test_p[i].r.x, &test_p[i].r.y, &test_p[i].r.z);
    }
    fclose(file);

    if(!APPROX_EQUAL(time, 0)) {
        printf("\n\tERROR: Wrong time, expected 0, obtained %.4e\n", time);
        return false;
    }

    for(int i = 0; i < N_PARTICLES; i++) {
        if(!APPROX_EQUAL(p[i].r.x, test_p[i].r.x) || !APPROX_EQUAL(p[i].r.y, test_p[i].r.y) || !APPROX_EQUAL(p[i].r.z, test_p[i].r.z)) {
            printf("\n\tERROR: Wrong position for particle %d, expected (%.4e, %.4e, %.4e), obtained (%.4e, %.4e, %.4e)\n", 
                    i, p[i].r.x, p[i].r.y, p[i].r.z, test_p[i].r.x, test_p[i].r.y, test_p[i].r.z);
            return false;
        }
    }

    return true;
}

int main() {
    int passed = 0, n_test = 0;
    bool status = true;

    printf("*****************************\n* TESTING SOLAR SYSTEM CODE *\n*****************************\n\n");
    RUN_TEST(test_substractVectors);
    RUN_TEST(test_norm);
    RUN_TEST(test_calculateDistance);
    RUN_TEST(test_calculateForce);
    RUN_TEST(test_potentialEnergy);
    RUN_TEST(test_kineticEnergy);
    RUN_TEST(test_mechanicalEnergy);
    RUN_TEST(test_evolutionVerlet);
    RUN_TEST(test_loadParameters);
    RUN_TEST(test_loadInitialConditions);
    RUN_TEST(test_resetFile);
    RUN_TEST(test_writeEvolution);

    printf("\nTests succesfully completed: %d/%d\n", passed, n_test);

    return n_test - passed;
}