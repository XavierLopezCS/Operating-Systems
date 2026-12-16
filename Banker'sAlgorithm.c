#include <stdio.h>
#include <stdlib.h>

// Declare dynamic arrays/vectors and global variables
int *resour = NULL;
int *avail = NULL;
int *max = NULL;
int *allo = NULL;
int *need = NULL;

int num_processes = 0;
int num_resources = 0;

//*********************************************************
void PrintVector(int *vector, char *title) {
	// declare local variables
	// for loop j: print each resource index 
	// for loop j: print value of vector[j]
	printf("%s\n", title);
    printf("    ");
    
    for (int j = 0; j < num_resources; j++){
        printf("%4s%d", "r", j);
    }
    printf("\n");
    
    printf("    ");
    for (int j = 0; j < num_resources; j++) {
        printf("%5d", vector[j]);
    }
    printf("\n\n");
    
	return;
}

//*************************************************************
void PrintMatrix(int *matrix, char *title) { 
	// declare local variables 
	// for loop j: print each resource index 
	// for each process i: 
		// for each resource j: 
			// print value of matrix[i,j]
			
	printf("%s\n", title);
    printf("    ");
    for (int j = 0; j < num_resources; j++)
        printf("%4s%d", "r", j);
    printf("\n");

    for (int i = 0; i < num_processes; i++) {
        printf("p%-2d ", i);
        for (int j = 0; j < num_resources; j++)
            printf("%5d", matrix[i*num_resources+j]);
        printf("\n");
    }
    printf("\n");
	return;
}


//**************************************************************
void ResourceClaim() {
	// declare local variables
	int units;
	
	// prompt for number of resources 
	printf("Enter number of resources: ");
	scanf("%d", &num_resources);
	
	
	// allocate memory for vectors 
	resour = (int*)malloc(num_resources * sizeof(int));
	avail = (int *)malloc(num_resources * sizeof(int));
	
	// for each resource, prompt for number of units, set resource and available vectors indices
	printf("Enter number of units for resources (r0 to r%d): ", num_resources-1);
	
	for (int i = 0; i < num_resources; i++){
	    scanf("%d", &resour[i]);
	    avail[i] = resour[i];
	}
	
	// prompt for number of processes
	printf("Enter number of processes: ");
	scanf("%d", &num_processes);
	
	// allocate memory for arrays
	max = (int *)malloc( (num_processes * num_resources) * sizeof(int));
	allo = (int *)malloc( (num_processes * num_resources) * sizeof(int));
	need = (int *)malloc( (num_processes * num_resources) * sizeof(int));
	
	// for each process, for each resource, prompt for maximum number of units requested by process, update maxclaim and need arrays  
	for (int i = 0; i < num_processes; i++){
	    printf("Enter number of units process p%d will claim from each resource (r0 to r%d): ", i, num_resources-1);
	    for (int j = 0; j < num_resources; j++){
	        scanf("%d", &units);
	        max[i*num_resources+j] = units;
	        need[i*num_resources+j] = units;
	    }// for each resource
	}// for each process
	
	// for each process, for each resource, prompt for number of resource units allocated to process 
	for (int i = 0; i < num_processes; i++){
	    printf("Enter number of units each resource (r0 to r%d) currently allocated to process p%d: ", num_resources-1, i);
	    for (int j = 0; j < num_resources; j++){
	        scanf("%d", &units);
	        allo[i*num_resources+j] = units;
	        avail[j] -= units;
	        need[i*num_resources+j] -= units;
	        
	    }// for each resource
	}// for each process
	
	// print resource vector, available vector, maxclaim array, allocated array, need array 
	PrintVector(resour, "Resources:");
	PrintVector(avail, "Available:");
	PrintMatrix(max, "Max CLaim:");
	PrintMatrix(allo, "Allocated:");
	PrintMatrix(need, "Need:");
	
	return;
}


//**************************************************************
void ResourceRequest() {
	// declare local variables
	int pro = 0;
	int req = 0;
	int units = 0;
	
	// prompt for process (i) , resource (j) , and number of units (units) requested
	printf("Enter requesting process: p");
	scanf("%d", &pro);
	printf("Enter requested resource: r");
	scanf("%d", &req);
	printf("Enter number of units process p%d is requesting from resource r%d: ", pro, req);
	scanf("%d", &units);
	
	int current = pro * num_resources + req;
	
	// if enough units available and request is less than need
    if( (units <= avail[req]) && (units <= need[current]) ){
	        
        // reduce number of available units
        avail[req] -= units;
		
        // increase number of allocated units
        allo[current] += units;
		
        // reduce number of needed units
        need[current] -= units;
        
    } // if the request is valid
    else{
        printf("REQUEST DENIED");
    }
	
	// print updated available, allocated, and need vectors/matrices
    PrintVector(avail, "Available:");
    PrintMatrix(allo, "Allocated:");
    PrintMatrix(need, "Need:");
	return;
}


//**************************************************************
void ResourceRelease() {
	// declare local variables
	int real = 0;
	int reso = 0;
	int units = 0;
	
	// prompt for process, resource, and number of units requested
	printf("Enter releasing processer: p");
	scanf("%d", &real);
	printf("Enter released resource: r");
	scanf("%d", &reso);
	printf("Enter number of units process p%d is releasing from resource r%d: ", real, reso);
	scanf("%d", &units);
	
	int current = real*num_resources+reso;
	
	// if enough units allocated
	if (units <= allo[current]){
		// increase number of available units
		avail[real] += units;
		
		// reduce number of allocated units
		allo[current] -= units;
		
		// increase number of needed units
		need[current] += units;
		
		// print updated available, allocated, and need vectors/matrices
	    PrintVector(avail, "Available:");
        PrintMatrix(allo, "Allocated:");
        PrintMatrix(need, "Need:");
	}
	// else
	else{
		//print message that release cannot be performed
		printf("RELEASE DENIED");
	}
	
	return;
}


//******************************************************************
void SafeSequence() {
	// declare local variables
	int num_done = 0;
	int *done = (int *)calloc(num_processes, sizeof(int));
	int *sequence;
	int yes;
	int atLeast = 1;
	
	// do-while not all processes are processed
	do {
		atLeast = 0;
		
		// for each process
		for (int i = 0; i < num_processes; i++){
		    yes = 1;
		
			// if process has not been processed yet
			if(done[i] == 0){
			
				// print message comparing need vector with available vector
				printf("Comparing: < ");
				
				// for each resource
				for (int j = 0; j < num_resources; j++){
				    printf("%d ", need[i*num_resources+j]);
			    }
			    printf("> <= < ");
		        for (int j = 0; j < num_resources; j++){
		            printf("%d", avail[i*num_resources+j]);
			    }
			    printf(" > : ");
				    
				// check for safe processing by comparing process' need vector to available vector 
	      		for (int j = 0; j < num_resources; j++){
	      		    yes &= ( (need[i*num_resources+j] <= avail[j]) );
	      		}
	      			
	      			// if each resource is available
	      			if (yes == 1){
	      			    
					    // print message that process can be processed
					    printf("Safe to Process p%d", i);
					    atLeast = 1;
					    
					    done[i] = 1;
					    
					    // update number of available units of resource
					    // for each resource free all resources allocated to process 
					    for (int j = 0; j < num_resources; j++){
					        avail[j] += allo[i*num_resources+j];
					        allo[i*num_resources+j] = 0;
					    }
					    sequence[num_done] = i;
					    
					    // increment number of sequenced processes
					    num_done++;
	      			}
	      			
	      			// else print message that process cannot be processed
	      			else{
	      			    printf("Not Safe to Process p%d", i);
	      			}
	      			printf("\n");
			} // if done == 0
		    
		} // for loop
	
	} while( (num_done < num_processes) && (atLeast == 1) ); // while loop
	
	//if (no process was processed in the final round of the for-loop)
	if (num_done < num_processes){
		
		// print message of deadlock among processes not processed
		printf("THERE IS DEADLOCK PANIC PANIC PANIC");
		
	}
	// else print safe sequence of processes
	else{
	    printf("Safe Sequence of Processes: ");
	    for (int i = 0; i < num_processes; i++){
	        printf("p%d ", sequence[i]);
	    }
	    printf("\n\n");
	}
	return;
}


//******************************************************************
void Quit() {
	// check if vectors/array are not NULL--if so, free each vector/array
    if (resour != NULL){ 
        free(resour);
        resour = NULL; 
    }
    if (avail != NULL){
        free(avail); 
        avail  = NULL;
    }
    if (max != NULL) {
        free(max);
        max = NULL;
    }
    if (allo != NULL) {
        free(allo);
        allo = NULL; 
    }
    if (need != NULL) {
        free(need);
        need = NULL;
    }
    
	return;
}


//*************************************************************
int main() {
	// declare local vars 
	int choice = 0;
	
	// while user has not chosen to quit
	do{
		// print menu of options
		printf("Banker's Algorithm\n");
		printf("----------------------\n");
		printf("1) Enter Resource Claim Graph Data\n");
		printf("2) Request Resource by a Process\n");
		printf("3) Release Resource from a Process\n");
		printf("4) Determine Safe Sequence of Processes\n");
		printf("5) Quit Program\n\n");
		printf("Enter Selection: ");
		
		// prompt for menu selection
		scanf("%d", &choice);
		
		// call appropriate procedure based on choice--use switch statement or series of if, else if, else statements 	
        switch (choice){
            case 1:
                ResourceClaim();
                break;
            case 2:
                ResourceRequest();
                break;
            case 3:
                ResourceRelease();
                break;
            case 4:
                SafeSequence();
                break;
            case 5:
                Quit();
                break;
            default:
			    printf("Invalid choice. Please try again.\n");
			    break;
        }

	}while(choice != 5); // while loop 
	
	return 0; // indicates success 
} // end of procedure 
