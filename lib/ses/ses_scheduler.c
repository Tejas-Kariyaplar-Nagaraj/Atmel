/* INCLUDES *******************************************************************/
#include <stdlib.h>
#include "ses_timer.h"
#include "ses_scheduler.h"
#include "util/atomic.h"


/* PRIVATE VARIABLES *********************************************************/

/**
 * We make sure that the list is accessed only within atomic sections
 * protected by a memory barrier --> no volatile necessary
 */
static task_descriptor_t * taskList = NULL;
static volatile system_time_t currentTime = 0;


/* FUNCTION DEFINITION *************************************************/

static void scheduler_update(void) {

     currentTime++;  // <-- 1ms tick

    task_descriptor_t * curr = taskList;

    while (curr != NULL) {
        if (curr->expire > 0) {
            curr->expire--;
        }

        if (curr->expire == 0) {
            curr->execute = 1;
            if (curr->period > 0) {
                curr->expire = curr->period;
            }
        }

        curr = curr->next;
    }
}


void scheduler_init() {
        taskList = NULL;
        timer0_setCallback(scheduler_update);  // Called every 1 ms
        timer0_start();
}

void scheduler_run(){
    while (1) {
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
            task_descriptor_t* curr = taskList;
            

            while (curr != NULL) {
                if (curr->execute) {
                    curr->execute = 0;

                    task_descriptor_t* next = curr->next; //storge
                    

                    if (curr->period == 0) {
                        // One-shot task, remove
                        scheduler_remove(curr);  // Remove before executing
                        curr->task(curr->param);  // Execute one-shot task
                        curr = next;
                        continue;
                    }
                    curr->task(curr->param); //Execute periodic task
                }
                
                curr = curr->next;
            }
        }
    }
}

bool scheduler_add(task_descriptor_t * toAdd) {
    if(toAdd == NULL || toAdd->task==NULL){
        return(false);
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        task_descriptor_t* curr = taskList;

        // Check if already in list
        while (curr != NULL) {
            if (curr == toAdd) return false;
            curr = curr->next;
        }
        // Insert at head
        toAdd->next = taskList;
        toAdd->execute = 0;
        taskList = toAdd;
        
    }

    return true;
    
}

void scheduler_remove(const task_descriptor_t * toRemove){
    if (toRemove == NULL) return;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        task_descriptor_t* curr = taskList;
        task_descriptor_t* prev = NULL;

        while (curr != NULL) {
            if (curr == toRemove) {
                if (prev == NULL) {
                    taskList = curr->next;
                } else {
                    prev->next = curr->next;
                }
                break;
            }
            prev = curr;
            curr = curr->next;
        }
    }
}

system_time_t scheduler_getTime(void) {
    system_time_t t;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        t = currentTime;
    }
    return t;
}

void scheduler_setTime(system_time_t time) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        currentTime = time;
    }
}
