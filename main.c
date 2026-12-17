
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "traffic.h"
#include "signals.h"

#define SIMULATION_DURATION 180

/* Check command-line inputs */

int validate_mode(char mode[])
{
    return strcmp(mode, "fixed") == 0 ||
           strcmp(mode, "adaptive") == 0;
}

int validate_weather(char weather[])
{
    return strcmp(weather, "normal") == 0 ||
           strcmp(weather, "rain") == 0 ||
           strcmp(weather, "heavy_rain") == 0;
}

int validate_seed(char seed[])
{
    if (seed[0] == '\0')
        return 0;

    for (int i = 0; seed[i] != '\0'; i++)
    {
        if (seed[i] < '0' || seed[i] > '9')
            return 0;
    }

    return 1;
}

/* Generate random vehicle arrivals */

int generate_arrivals(void)
{
    return rand() % 3;
}

/* Weather affects road capacity */

int get_departure_capacity(char weather[])
{
    if (strcmp(weather, "normal") == 0)
        return 3;

    if (strcmp(weather, "rain") == 0)
        return 2;

    if (strcmp(weather, "heavy_rain") == 0)
        return 1;

    return 0;
}

/* Calculate green-light duration */

int get_green_duration(
    SignalPhase phase,
    char mode[],
    TrafficDirection directions[])
{
    if (strcmp(mode, "fixed") == 0)
        return 30;

    int queue = 0;

    if (phase == NS_GREEN)
    {
        queue = directions[0].queue_length +
                directions[1].queue_length;
    }
    else if (phase == EW_GREEN)
    {
        queue = directions[2].queue_length +
                directions[3].queue_length;
    }

    int duration = 10 + queue / 2;

    if (duration < 10)
        duration = 10;

    if (duration > 40)
        duration = 40;

    return duration;
}

/* Duration of signal phases */

int phase_duration(SignalPhase phase, char mode[],
                   TrafficDirection directions[])
{
    switch (phase)
    {
        case NS_GREEN:
        case EW_GREEN:
            return get_green_duration(phase, mode, directions);

        case NS_YELLOW:
        case EW_YELLOW:
            return 5;

        case ALL_RED:
            return 2;

        default:
            return 0;
    }
}

/* Display traffic-light phase */

void display_phase(SignalPhase phase)
{
    switch (phase)
    {
        case NS_GREEN:
            printf("North/South: GREEN\n");
            break;

        case NS_YELLOW:
            printf("North/South: YELLOW\n");
            break;

        case EW_GREEN:
            printf("East/West: GREEN\n");
            break;

        case EW_YELLOW:
            printf("East/West: YELLOW\n");
            break;

        case ALL_RED:
            printf("ALL DIRECTIONS: RED\n");
            break;
    }
}

/* Check for emergency vehicles */

int emergency_axis(TrafficDirection directions[])
{
    if (directions[0].emergency_waiting ||
        directions[1].emergency_waiting)
        return 0;

    if (directions[2].emergency_waiting ||
        directions[3].emergency_waiting)
        return 1;

    return -1;
}

/* Move to the next safe signal phase */

SignalPhase next_phase(
    SignalPhase current_phase,
    TrafficDirection directions[],
    int *last_axis)
{
    switch (current_phase)
    {
        case NS_GREEN:
            return NS_YELLOW;

        case NS_YELLOW:
            *last_axis = 0;
            return ALL_RED;

        case EW_GREEN:
            return EW_YELLOW;

        case EW_YELLOW:
            *last_axis = 1;
            return ALL_RED;

        case ALL_RED:
        {
            int emergency = emergency_axis(directions);

            if (emergency == 0)
                return NS_GREEN;

            if (emergency == 1)
                return EW_GREEN;

            if (*last_axis == 0)
                return EW_GREEN;

            return NS_GREEN;
        }

        default:
            return NS_GREEN;
    }
}

/* Release vehicles during a green phase */

void release_vehicles(
    TrafficDirection directions[],
    SignalPhase phase,
    int capacity)
{
    int first;
    int second;

    if (phase == NS_GREEN)
    {
        first = 0;
        second = 1;
    }
    else if (phase == EW_GREEN)
    {
        first = 2;
        second = 3;
    }
    else
    {
        return;
    }

    int indices[2] = {first, second};

    for (int i = 0; i < 2; i++)
    {
        int direction = indices[i];

        /* Emergency vehicle receives priority */

        if (directions[direction].emergency_waiting &&
            directions[direction].queue_length > 0)
        {
            directions[direction].queue_length--;
            directions[direction].total_departures++;
            directions[direction].emergency_waiting = false;
        }

        /* Release normal vehicles */

        int departures = capacity;

        if (departures > directions[direction].queue_length)
            departures = directions[direction].queue_length;

        directions[direction].queue_length -= departures;
        directions[direction].total_departures += departures;
    }
}

/* Main simulation */

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: %s <mode> <weather> <random_seed>\n", argv[0]);
        return 1;
    }

    if (!validate_mode(argv[1]))
    {
        printf("Invalid mode. Use fixed or adaptive.\n");
        return 1;
    }

    if (!validate_weather(argv[2]))
    {
        printf("Invalid weather. Use normal, rain or heavy_rain.\n");
        return 1;
    }

    if (!validate_seed(argv[3]))
    {
        printf("Invalid seed. Enter a non-negative integer.\n");
        return 1;
    }

    int random_seed = atoi(argv[3]);
    srand((unsigned int)random_seed);

    char *mode = argv[1];
    char *weather = argv[2];

    printf("=================================\n");
    printf("CAPTAIN SAVE THE TRAFFIC\n");
    printf("=================================\n");
    printf("Mode: %s\n", mode);
    printf("Weather: %s\n", weather);
    printf("Random seed: %d\n", random_seed);

    TrafficDirection directions[4] = {
        {'N', 0, 0, 0, false},
        {'S', 0, 0, 0, false},
        {'E', 0, 0, 0, false},
        {'W', 0, 0, 0, false}
    };

    SignalPhase current_phase = NS_GREEN;

    int last_axis = 1;
    int simulation_time = 0;
    int phase_remaining = phase_duration(
        current_phase, mode, directions);

    int capacity = get_departure_capacity(weather);

    int maximum_queue = 0;
    int total_waiting_time = 0;
    int emergency_created = 0;

    printf("\nSimulation starting...\n");

    display_phase(current_phase);

    while (simulation_time < SIMULATION_DURATION)
    {
        /* Create an emergency vehicle at second 50 */

        if (simulation_time == 50 && !emergency_created)
        {
            directions[0].queue_length++;
            directions[0].total_arrivals++;
            directions[0].emergency_waiting = true;

            emergency_created = 1;

            printf("\nEMERGENCY VEHICLE: North direction!\n");
        }

        /* Generate new traffic */

        for (int i = 0; i < 4; i++)
        {
            int arrivals = generate_arrivals();

            directions[i].queue_length += arrivals;
            directions[i].total_arrivals += arrivals;
        }

        /* Measure queues */

        for (int i = 0; i < 4; i++)
        {
            total_waiting_time += directions[i].queue_length;

            if (directions[i].queue_length > maximum_queue)
            {
                maximum_queue = directions[i].queue_length;
            }
        }

        /* Release vehicles only during green */

        release_vehicles(directions, current_phase, capacity);

        /* Advance simulated time */

        phase_remaining--;
        simulation_time++;

        /* Change traffic-light phase */

        if (phase_remaining <= 0)
        {
            current_phase = next_phase(
                current_phase, directions, &last_axis);

            phase_remaining = phase_duration(
                current_phase, mode, directions);

            printf("\nTime: %d seconds\n", simulation_time);

            display_phase(current_phase);
        }
    }

    /* Final results */

    int total_cars_passed = 0;

    int total_arrivals = 0;

    printf("\n=================================\n");
    printf("SIMULATION RESULTS\n");
    printf("=================================\n");

    for (int i = 0; i < 4; i++)
    {
        printf("\nDirection: %c\n", directions[i].direction);
        printf("Total arrivals: %d\n", directions[i].total_arrivals);
        printf("Total departures: %d\n", directions[i].total_departures);
        printf("Remaining queue: %d\n", directions[i].queue_length);

        total_cars_passed += directions[i].total_departures;
        total_arrivals += directions[i].total_arrivals;
    }

    double average_waiting_time = 0.0;

    if (total_cars_passed > 0)
    {
        average_waiting_time =
            (double)total_waiting_time / total_cars_passed;
    }

    printf("\n=================================\n");
    printf("PERFORMANCE METRICS\n");
    printf("=================================\n");

    printf("Simulation duration: %d seconds\n", simulation_time);
    printf("Total arrivals: %d\n", total_arrivals);
    printf("Total cars passed: %d\n", total_cars_passed);
    printf("Maximum queue: %d vehicles\n", maximum_queue);
    printf("Average waiting time: %.2f seconds\n",
           average_waiting_time);

    printf("\nSimulation completed successfully.\n");

    return 0;
}
