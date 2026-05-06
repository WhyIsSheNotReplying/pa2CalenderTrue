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
#include <assert.h>

// Refer to calendar.h for the required behaviors of each function

int add_event(week_t *week, time_t start_time, time_t end_time, char *name) {
    static int next_id;
    int day_idx= -1;

    for(int i=0;i<DAYS_IN_WEEK;i++){
	if(same_date(start_time, week->days[i].date)){
     	    day_idx =i;
	    break;
	}		
    }
    if(day_idx == -1) return -1;

    day_t* day = &week->days[day_idx];
    
    for(event_t *curr = day->events; curr != NULL; curr = curr->next){
	if(start_time < curr-> end_time && end_time > curr->start_time){
    	    return -1;
	}		
    }

    event_t * new_ev = malloc(sizeof(event_t));
    new_ev->name = strdup(name);
    new_ev->id = next_id++;
    new_ev->start_time = start_time;
    new_ev->end_time = end_time;
    new_ev->next = NULL;

    if(day-> events == NULL || start_time < day->events->start_time){
    	new_ev -> next = day-> events;
	day -> events = new_ev;
    }else{
	event_t* curr = day->events;
	while(curr->next !=NULL && curr->next->start_time < start_time){
	    curr = curr->next;
	}
	new_ev->next = curr->next;
	curr->next = new_ev;
    }
    day->num_events++;

    return new_ev->id;
}

int remove_event(week_t *week, int id) {
    for(int i=0;i<DAYS_IN_WEEK; i++){
        event_t *prev =NULL;
	event_t *curr =week->days[i].events;

	while(curr != NULL){
	    if(curr->id == id){
	        //disconnect the events
	        if(prev == NULL){
		    week->days[i].events = curr->next;
		}else{
		    prev->next = curr->next;
		}

		week->days[i].num_events--;
		
		//free both the char* name and event_t* itself
		free(curr->name);
		free(curr);
		return 0;
	    }
	    prev = curr;
	    curr = curr->next;

	}
    }

    return -1;
}

int search_event(week_t *week, const char *query, event_t *results[]) {
    int count =0;
    for(int i=0; i< DAYS_IN_WEEK; i++){
        for(event_t* curr = week->days[i].events; curr!=NULL && count<10; curr=curr->next){
	    
	    if(strcasestr(curr->name, query)!=NULL){
		results[count++] = curr; // at count, not count++
	    }
	}
    }
    return count;
}

int reschedule_event(week_t *week, int id, time_t start_time, time_t end_time) {
    event_t *ev = NULL;
    char *event_name = NULL;

    for(int i=0;i<DAYS_IN_WEEK;i++){
	event_t *curr = week->days[i].events;
	while(curr != NULL){
	    if(curr->id == id){
		ev = curr;
		event_name = strdup(curr->name);
		break;
	    }
	    curr = curr->next;
	}

	if(ev!=NULL) break;
    }
    
    if(ev == NULL) return 1; //event not found
    
    int new_id = add_event(week,start_time,end_time,event_name);
    
    if(new_id ==-1){ //failed to add event
	free(event_name);
    	return -1;
    }

    remove_event(week,id);
    free(event_name);

    return 0;
}

void free_week(week_t *week) {
    if(week == NULL) return;
    for(int i=0;i<DAYS_IN_WEEK;i++){
	event_t *curr = week->days[i].events;
	
	while(curr!=NULL){
	    event_t *next = curr->next;
	    free(curr->name);
	    free(curr);
	    //move to free next
	    curr = next;
	}

	week->days[i].events = NULL;
	week->days[i].num_events =0;
    }
    free(week);
}

static void test_add_event(){
    week_t w;
    for(int i=0;i<DAYS_IN_WEEK;i++){
    	w.days[i].date =APR_22 + i *24 *3600;
	w.days[i].events = NULL;
	w.days[i].num_events =0;
    }
    int id =add_event(&w, APR_22 + 10*3600, APR_22 + 11*3600, "Test");
    assert(id ==1);
    assert(w.days[0].num_events==1);
    assert(strcmp(w.days[0].events->name,"Test")==0);
    free(w.days[0].events->name);
    free(w.days[0].events);
}

static void test_remove_event(){
    week_t w;
    for(int i=0;i<DAYS_IN_WEEK;i++){
        w.days[i].date =APR_22 + i *24 *3600;
        w.days[i].events = NULL;
        w.days[i].num_events =0;
    }
    int id =add_event(&w, APR_22 + 10*3600, APR_22 + 11*3600, "Test");
    int ret = remove_event(&w, id);
    assert(ret ==0);
    assert(w.days[0].num_events==0);
}

static void test_search_event(){
    week_t w;
    for(int i=0;i<DAYS_IN_WEEK;i++){
        w.days[i].date =APR_22 + i *24 *3600;
        w.days[i].events = NULL;
        w.days[i].num_events =0;
    }
    add_event(&w, APR_22 + 10*3600, APR_22 + 11*3600, "Test");
    event_t* results[10];

    int count = search_event(&w, "test", results);
    assert(count ==1);
    free_week(&w);
}

static void test_reschedule_event(){
    week_t w;
    for(int i=0;i<DAYS_IN_WEEK;i++){
        w.days[i].date =APR_22 + i *24 *3600;
        w.days[i].events = NULL;
        w.days[i].num_events =0;
    }
    int id =add_event(&w, APR_22 + 10*3600, APR_22 + 11*3600, "Test");
    int ret =reschedule_event(&w, id, APR_22 + 15*3600, APR_22 + 16*3600);

    assert(ret ==0);
    assert(w.days[0].events->start_time == APR_22 + 15*3600);
    free_week(&w);
}

static void test_free_week(){
    week_t *w = malloc(sizeof(week_t));
    for(int i=0;i<DAYS_IN_WEEK;i++){
	w->days[i].date =APR_22 + i *24 *3600;
        w->days[i].events = NULL;
        w->days[i].num_events =0;
    }    
    add_event(w, APR_22 + 10*3600, APR_22 + 11*3600, "Test");
    free_week(w);
    // will crash if leak
}

void call_all_test_functions(void){
    test_add_event();
    test_remove_event();
    test_search_event();
    test_reschedule_event();
    test_free_week();
}




