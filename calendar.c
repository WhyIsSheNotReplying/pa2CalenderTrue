/**
 * CSE 29: Systems Programming and Software Tools
 * Spring Quarter 2026
 * Programming Assignment 2
 *
 * calendar.c
 * @file This file contains the implementation of functions for
 * the calendar program that students implement.
 *
 * Author: CSE 29 Spring 2026 PA Team (and you!)
 * April 2026
 */

/**
 * These are the only imports you are allowed to use.
 * Do not include any other libraries or headers.
 */

#define _GNU_SOURCE // So that you can use strcasestr
#include "calendar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Refer to calendar.h for the required behaviors of each function

int add_event(week_t *week, time_t start_time, time_t end_time, char *name) {
    // TODO
}

int remove_event(week_t *week, int id) {
    // TODO
}

int search_event(week_t *week, const char *query, event_t *results[]) {
    // TODO
}

int reschedule_event(week_t *week, int id, time_t start_time, time_t end_time) {
    // TODO
}

void free_week(week_t *week) {
    // TODO
}
