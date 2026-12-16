// Assignment 2 Batch Process Scheduling - Xavier Lopez

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// declare global variables including a table structure to hold scheduling information
// optional: define a function that finds the maximum of two integers

struct node {
	int process_ID;
	int arrival;
	int total_cycles;
	int start;
	int end;
	int turnaround;
	int done;
	int already_started;
	int remaining_cycles;

}*table = NULL;

typedef struct node table_type;

int num_processes;

#define max(a,b) (a > b ? a : b)

//***************************************************************
void PrintTable() {
	// declare local variables
	// print table header
	printf("\nPID\tArrival\tTotal\tStart\tEnd\tTurnaround\n--------------------------------------------\n");
	// for each process
	// print the contents (id, arrival time, total_cycles) of each field of the table's index
	// if process has been scheduled ("done" field is 1, print other contents (start time, end time, turnaround time)
	for (int i = 0; i < num_processes; i++) {
		printf("%d", table[i].process_ID);
		printf("\t%d", table[i].arrival);
		printf("\t%d", table[i].total_cycles);
		if (table[i].done == 1) {
			printf("\t%d", table[i].start);
			printf("\t%d", table[i].end);
			printf("\t%d", table[i].turnaround);
		}
		printf("\n");
	}
	
	return;
}


//*************************************************************
void parameters() {
	// declare local variables
	// prompt for total number of processes
	printf("Enter total number of processes: ");
	scanf("%d", &num_processes);
	// allocate memory for table to hold process parameters

	table = (table_type*)calloc(num_processes, sizeof(table_type));

	// for each auto-numbered process (starting from 0):
	// prompt for arrival time, and total cycle time
	for (int i = 0; i < num_processes; i++) {
		table[i].process_ID = i;
		printf("Enter Arrival time for process ");
		printf("%d", i);
		printf(": ");
		scanf("%d", &table[i].arrival);

		printf("Enter total cycles for process ");
		printf("%d", i);
		printf(": ");
		scanf("%d", &table[i].total_cycles);
		printf("\n");
	}

	// print contents of table
	PrintTable();
	return;
}


//*************************************************************
void fifo() {
	// declare (and initialize when appropriate) local variables
	int num_done = 0;
	int earliest_arrival;
	int earliest_index;
	int current = 0;

	// for each process, reset "done" field to 0
	for (int i = 0; i < num_processes; i++){
		table[i].done = 0;
	}

	// update current cycle time and increment number of processes scheduled
	// while there are still processes to schedule
	while (num_done < num_processes) {
	    
	    // initialize the earliest arrival time to INT_MAX (largest integer value)
		earliest_arrival = INT_MAX;
		
		// for each process not yet scheduled
		for (int i = 0; i < num_processes; i++) {
			if (table[i].done == 0) {
			    
			    // check if process has earlier arrival time than current earliest and update
				if (table[i].arrival < earliest_arrival) {
					earliest_arrival = table[i].arrival;
					earliest_index = i;
				}
			}
		}
		
		// set start time,
		table[earliest_index].start = max(table[earliest_index].arrival, current);
		
		// end time,
		table[earliest_index].end = table[earliest_index].start + table[earliest_index].total_cycles;
		
		// turnaround time,
		table[earliest_index].turnaround = table[earliest_index].end - table[earliest_index].start;
		
		// and done fields for unscheduled process with earliest arrival time
		table[earliest_index].done = 1;
		current = table[earliest_index].end;
		num_done++;
	}

	// print contents of table
	PrintTable();

	return;
}


//*************************************************************
void sjf() {
	// declare (and initialize when appropriate) local variables
	int num_done = 0;
	int current_time = 0;
	int lowest;
	int earliest;
	
	// for each process, reset "done" field to 0
	for (int i = 0; i < num_processes; i++){
	    table[i].done = 0;
	}
	
	// while there are still processes to schedule
	while (num_done < num_processes){
	    lowest = -1;
	    // initialize the lowest total cycle time to INT_MAX (largest integer value)
	    int lowest_total_time = INT_MAX;
	
	    // for each process not yet scheduled
	    for (int i = 0; i < num_processes; i++){
	        if (table[i].done == 0){
	       
	            // check if process has lower total cycle time than current lowest and has arrival time less than current cycle time and update
	            if(table[i].total_cycles < lowest_total_time && table[i].arrival <= current_time){
	                lowest_total_time = table[i].total_cycles;
	                lowest = i;
	            }
	        
	        }
	    }
	    
	    if (lowest == -1){
	        earliest = INT_MAX;
	        for (int i = 0; i < num_processes; i++){
	            if (table[i].done == 0 && table[i].arrival < earliest){
	                earliest = table[i].arrival;
	                
	            }
	            
	        }
	        current_time = earliest;
	        continue;
	        
	    }
	    
	    // set start time,
	    table[lowest].start = current_time;
	
	    // end time,
	    table[lowest].end = table[lowest].start + table[lowest].total_cycles;
	
	    // turnaround time,
	    table[lowest].turnaround = table[lowest].end - table[lowest].arrival;
	
	    //done fields for unscheduled process with lowest (and available) total cycle time
        table[lowest].done = 1;
	
	    // update current cycle time and increment number of processes scheduled
	    current_time = table[lowest].end;
	    num_done++;
	
	}
	
	// print contents of table
	PrintTable();
	
	return;
}


//*************************************************************
void srt() {
	// declare (and initilize when appropriate) local variables
	int num_done = 0;
	int current_time = 0;
	int lowest;
	int earliest;
	
	// for each process, reset "done", "total_remaining" and "already_started" fields to 0
	for (int i = 0; i < num_processes; i++){
        table[i].done = 0;
        table[i].already_started = 0;
        table[i].remaining_cycles = table[i].total_cycles;
	}
	
	// while there are still processes to schedule
	while (num_done < num_processes){
	   // initialize the lowest total remaining time to INT_MAX (largest integer value)
	   int lowest_total_time = INT_MAX;
	   lowest = -1;
	   
	   // for each process not yet scheduled
	   for (int i = 0; i < num_processes; i++){
	       
	       if (table[i].done == 0){
	           // check if process has lower total remaining time than current lowest and has arrival time less than current cycle time and update
	           if(table[i].remaining_cycles < lowest_total_time && table[i].arrival <= current_time){
	               lowest_total_time = table[i].remaining_cycles;
	               lowest = i;
	           }
	       }
	   }
	   
	   if (lowest == -1){
	       earliest = INT_MAX;
	       for (int i = 0; i < num_processes; i++){
	           if (table[i].done == 0 && table[i].arrival < earliest){
	               earliest = table[i].arrival;
	           }
	            
	       }
	       current_time = earliest;
	       continue;
	        
	   }
        
        // check if process already partially-scheduled
        if (table[lowest].already_started == 0){
	            
            // if so, set "start time", "already_started" fields of process with lowest (and available) total remaining cycle time
            table[lowest].start = current_time;
            table[lowest].already_started = 1;
        }
	    
	    // set end time, turnaround time of process with lowest (and available) total remaining cycle time
	    // decrement total remaining time of process with lowest (and available) total remaining cycle time
	    // if remaining time is 0, set done field to 1, increment cycle time and number of scheduled processes
	    table[lowest].remaining_cycles--;
	    current_time++;
	    
	    if (table[lowest].remaining_cycles == 0){
	        table[lowest].end = current_time;
	        table[lowest].turnaround = table[lowest].end - table[lowest].arrival;
	        table[lowest].done = 1;
	        num_done++;
	    }
	}
	
	// print contents of table
	PrintTable();
	
	return;
}


//*************************************************************
void quit() {
	// free the schedule table if not NULL
	if (table != NULL){
	    free(table);
	    table = NULL;
	}
	printf("the table is no more....\n");
	return;
}


//*************************************************************
int main() {
	// declare local vars
	// while user has not chosen to quit
	// print menu of options
	// prompt for menu selection
	// call appropriate procedure based on choice--use switch statement or series of if, else if, else statements
	// while loop
	int choice = 0;
	do {
		choice = 0;
		printf("\nBatch Processing\n");
		printf("-------------------------\n");
		printf("1) Enter Parameters\n");
		printf("2) Schedule Processes with FIFO Algorithm\n");
        printf("3) Schedule Processes with SJF Algorithm\n");
        printf("4) Schedule Processes with SRT Algorithm\n");
		printf("5) Quit Program and Free Memory\n");
		printf("\nEnter selection: ");
		scanf("%d", &choice);
		switch (choice) {
		case 1:
			parameters();
			break;
		case 2:
			fifo();
			break;
		case 3:
			sjf();
			break;
		case 4:
			srt();
			break;
		case 5:
		    quit();
		    break;
		default:
			printf("Invalid choice. Please try again.\n");
			break;
		};
		printf("\n");
	} while (choice != 5);


	return 1; // indicates success
} // end of procedure
