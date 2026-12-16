#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Declare global variables, including dynamic array to store sequence of traversed tracks
int *traversed = NULL;
int *done = NULL;
int Seqsize = 0;

/*********************************************************/
void Parameters() {	
	// prompt for the sequence size
	printf("Enter size of sequence: ");
	scanf("%d", &Seqsize);
	
	// allocate memory for the sequence of traversed tracks
	traversed = (int*)malloc((Seqsize + 1) * sizeof(int));
    done = (int*)malloc((Seqsize + 1) * sizeof(int));
    
    printf("\n");
    return;
} // "OPTION #1"


/*********************************************************/
void FIFO() {
	// declare local variables
	int startingTrack = 0;
	int distance = 0;
	
	// prompt for starting track, store in index 0
	printf("Enter starting track: ");
	scanf("%d", &startingTrack);
	traversed[0] = startingTrack;
	
	// prompt for sequence of tracks to seek, store in index 1 to "sequence size"
	printf("Enter sequence of tracks to seek: ");
	for(int i = 1; i <= Seqsize; i++){
	    scanf("%d", &traversed[i]);
	}
	
	// calculate total distance of traversed tracks
	for (int i = 0; i <= Seqsize-1; i++){
	    if (traversed[i] < traversed[i+1]){
	        distance += traversed[i+1] - traversed[i];
	    }
	    else if (traversed[i] > traversed[i+1]){
	        distance += traversed[i] - traversed[i+1];
	    }
	}
	
	// print sequence of traversal
	printf("Traversed sequence from track %d: ", traversed[0]);
	for (int i = 1; i <= Seqsize; i++){
	    printf("%d", traversed[i]);
	    printf(" ");
	}
	printf("\n");
	
	// print total distance of tracks traversed
	printf("The distance of the traversed tracks from track %d is: %d", traversed[0], distance, "\n");
	printf("\n\n");
	
	return;
} // "OPTION #2"	


/*********************************************************/
void SSTF() {
	// declare local variables
	int startingTrack = 0;
	int currentTrack = 0;
	int distance = 0;
	int everyTrack = 0;
	int shortestDistance = 0;
	int BestTrack = 0;
	int currentDistance = 0;
	
	
	// prompt for starting track, store in index 0
	printf("Enter starting track: ");
	scanf("%d", &startingTrack);
	traversed[0] = startingTrack;
	
	// initializing an array that marks the tracks as traversed or not
	for (int i = 1; i <= Seqsize; i++) {
        done[i] = 0;
    }
	
	// prompt for sequence of tracks to seek, store in index 1 to "sequence size"
	printf("Enter sequence of tracks to seek: ");
	for(int i = 0; i <= Seqsize-1; i++){
	    scanf("%d", &traversed[i+1]);
	}
	
	// initialize current track and distance traversed to starting track   
    currentTrack = startingTrack;
	
	// begin printing sequence of traversal 
	printf("Traversed sequence from track %d: ", traversed[0]);
	
	// until every track is traversed
	while (everyTrack < Seqsize){
		
		// initilize shortest distance to INT_MAX
		shortestDistance = INT_MAX;
		
		// for each track in sequence
		for (int i = 1; i <= Seqsize; i++){
		    currentDistance = abs(traversed[i] - currentTrack);
		    
			// if not already traversed
			if(done[i] == 0){
				
				//if distance to traverse is shorter than current shortest distance
				if(currentDistance < shortestDistance){
					
					// set current shortest distance and index of the track	w/ shortest distance
		            shortestDistance = currentDistance;
		            BestTrack = i;
				}
			}
		}
		
		// set "done" value for track w/shortest distance to 1 (mark as traversed)
		done[BestTrack] = 1;
		
		// increment number of tracks that have been traversed
		everyTrack++;
		
		// update total distance traversed
		distance += shortestDistance;
		
		//set current track to new position, print position
		currentTrack = traversed[BestTrack];
		printf("%d", traversed[BestTrack]);
		printf(" ");
		
	}
	printf("\n");
  	
  	// print total distance traversed
	printf("The distance of the traversed tracks form track %d is: %d", traversed[0], distance);
	printf("\n\n");
	
	return;
} // "OPTION #3" 


/*********************************************************/
void SCAN() {
	// declare local variables
	int StartTrack = 0;
	int inDir = 0;
	int currentDistance = 0;
	int everyTrack = 0;
	int Distance = 0;
	int shortestDistance = 0;
	int BestTrack = 0;
	int atLeastOne = 0;
	int IsInDir = 0;
	
	// prompt for starting track, store in index 0
	printf("Enter starting track: ");
	scanf("%d", &StartTrack);
	traversed[0] = StartTrack;
	
	// initializing an array that marks the tracks as traversed or not
	for (int i = 1; i <= Seqsize; i++) {
        done[i] = 0;
    }
	
	// prompt for sequence of tracks to seek, store in index 1 to "sequence size"
	printf("Enter sequence of tracks to seek: ");
	for(int i = 1; i <= Seqsize; i++){
	    scanf("%d", &traversed[i]);
	}
	
	//prompt for initial direction (0=descreasing, 1=increasing)
	printf("Enter initial direction: (0=decreasing, 1=increasing): ");
	scanf("%d", &inDir);
	
	// initialize current track and distance traversed to starting track
	int currentTrack = StartTrack;
	
	// begin printing sequence of traversal 
	printf("Traversed sequence from track %d: ", traversed[0]);
	
	// until every track is traversed
	while (everyTrack < Seqsize){
	    atLeastOne = 0;
	    
		// initilize shortest distance to INT_MAX
		shortestDistance = INT_MAX;
		
		// for each track in sequence
		for (int i = 1; i <= Seqsize; i++){
		    
			// if not already traversed
			if (done[i] == 0){
				
				//if distance to traverse is shorter than current shortest distance in the current direction
				if (inDir == 1){
				    IsInDir = (traversed[i] >= currentTrack);
				}else{
				    IsInDir = (traversed[i] <= currentTrack);
				}
				
				if(IsInDir){
				    currentDistance = abs(traversed[i] - currentTrack);
				
				    if(currentDistance < shortestDistance){
					
					    // set current shortest distance and index of the track	w/ shortest distance
     				    shortestDistance = currentDistance;
     				    BestTrack = i;
     					
     				    // set flag that at least one track was traversed
			            atLeastOne = 1;
				    }
		        }
		    }
		}
		
		// if at least one track was traversed
    	if (atLeastOne == 1){		
    			
    		// set "done" value for track w/shortest distance to 1 (mark as traversed)
			done[BestTrack] = 1;
			
			// increment number of traversed tracks
			everyTrack++;
			
			// update total distance traversed
			Distance += shortestDistance;
			
			//set current track to new position, print position
		    currentTrack = traversed[BestTrack];
		    printf("%d", traversed[BestTrack]);
		    printf(" ");
    	}
    	
		// else change direction
		else{
		    inDir = 1 - inDir;
		}
	}
 	
 	// print total distance traversed
	printf("\nThe distance of the traversed tracks from track %d is: %d", traversed[0], Distance);
	printf("\n\n");
	return;
} // "OPTION #4"


/*********************************************************/
void CSCAN() {
	// declare local variables
	int StartTrack = 0;
	int currentDistance = 0;
	int everyTrack = 0;
	int Distance = 0;
	int shortestDistance = 0;
	int BestTrack = 0;
	int atLeastOne = 0;
	int largest = 0;
	
	// prompt for starting track, store in index 0
	printf("Enter starting track: ");
	scanf("%d", &StartTrack);
	traversed[0] = StartTrack;
	
	for (int i = 1; i <= Seqsize; i++) {
        done[i] = 0;
    }
	
	// prompt for sequence of tracks to seek, store in index 1 to "sequence size"
	printf("Enter sequence of tracks to seek: ");
	for(int i = 1; i <= Seqsize; i++){
	    scanf("%d", &traversed[i]);
	}
	
	// initialize current track and number traversed to starting track
	int currentTrack = StartTrack;
	
	// begin printing sequence of traversal 
	printf("Traversed sequence from track %d: ", traversed[0]);
	
	// until every track is traversed
	while (everyTrack < Seqsize){
		atLeastOne = 0;
		
		// initilize shortest distance to INT_MAX
		shortestDistance = INT_MAX;
		
		// for each track in sequence
		for (int i = 1; i <= Seqsize; i++){
			
			// if not already traversed
			if (done[i] == 0){
			    
				//if distance to traverse is shorter than current shortest distance and a positive value (only increasing direction)
				currentDistance = traversed[i] - currentTrack;
				if(currentDistance >= 0 && currentDistance < shortestDistance){
					
					// set current shortest distance and index of the track	w/ shortest distance
     				shortestDistance = currentDistance;
     				BestTrack = i;
     					
     				// set flag that at least one track was traversed
			        atLeastOne = 1;
				}
			}
		}
		
		// if at least one track was traversed
    	if (atLeastOne == 1){
    			
    		// set "done" value for track w/shortest distance to 1 (mark as traversed)
			done[BestTrack] = 1;
			
			// increment number of tracks that have been traversed
			everyTrack++;
			
			// if largest track was reached
			if(largest == 1){
				
				// update total distance traversed by derementing by distance to track (subtracts distance from 0 to track)
				Distance -= shortestDistance;
				
			    // reset "largest track" flag
			    largest = 0;
			    
			}
			// else
			else{	
				
				// update total distance traversed by distance to track
			    Distance += shortestDistance;
			
			}
			//set current track to new position, print position
			currentTrack = traversed[BestTrack];
			printf("%d ", traversed[BestTrack]);
		
    	}
    	
		// else (no track was traversed)
		else{	
			
			// update total distance by current track (adds remaining distance before going back to 0)
			Distance += currentTrack;
			
			// reset current track to 0 (loop back around)
			currentTrack = 0;
			
			// set "end reached" flag to 1
			largest = 1;
			
		}
	}
	
 	// print total distance traversed
	printf("\nThe distance of the traversed tracks from track %d is: %d\n\n", traversed[0], Distance);
	return;    
} // "OPTION #5


/***************************************************************/
void QuitFree() {
	// if sequence is not NULL, free sequence
	if(traversed != NULL){
	    free(traversed);
	}
	if (done != NULL){
	    free(done);
	}
	
	return;
} // "OPTION #6


/***************************************************************/
int main() {
	// declare local vars
	int choice = 0;
	
	// while user has not chosen to quit
	do{
		// print menu of options
		printf("Disk Scheduling\n");
		printf("---------------\n");
		printf("1) Enter Parameters\n");
		printf("2) Calculate distance to traverse tracks using FIFO\n");
		printf("3) Calculate distance to traverse tracks using SSTF\n");
		printf("4) Calculate distance to traverse tracks using Scan\n");
		printf("5) Calculate distance to traverse tracks using C-Scan\n");
		printf("6) Quit Program and free memory\n");
		
		// prompt for menu selection
		printf("\nEnter Selection: ");
		scanf("%d", &choice);
		
		// call appropriate procedure based on choice--use switch statement or series of if, else if, else statements
	    switch (choice){
	        case 1:
	            Parameters();
	            break;
	        case 2:
	            FIFO();
	            break;
            case 3:
                SSTF();
                break;
            case 4:
                SCAN();
                break;
            case 5:
                CSCAN();
                break;
            case 6:
                QuitFree();
                break;
	        default:
	            printf("Choose a better number...");
	            break;
	    }
	
	    
	}while (choice != 6);
	printf("Quitting program...");
	return 1; // indicates success
} // main	
