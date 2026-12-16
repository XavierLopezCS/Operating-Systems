#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

// decalare global variables including linked list of blocks containing id, starting address, ending address, link to next node in list
struct node {
	int id;
	int startAdd;
	int endAdd;
	struct node *link;
}*block = NULL;

int pm_size = 0;
int rm_size = 0;

//********************************************************************
void ParamEnter() {	
	// declare/initialize local variables
	// prompt for size of physical memory
	printf("Enter size of physical memory: ");
	scanf("%d", &pm_size); 
	
	// initilize remaining memory to size of physical memory
	rm_size = pm_size;
	
	// allocate memory for linked list of blocks
	block = malloc(sizeof(*block));
	
	// create "dummy" block with id -1, staring/ending address of 0 and link of NULL
	block->id = -1;
	block->startAdd = 0;
	block->endAdd = 0;
	block->link = NULL;
	
	printf("\n\n");
	return;
}


/********************************************************************/
void PrintTable() {
	// declare/initialize local variables
	struct node *currentBlock = block->link;
	
	// print header of table containing fields: ID, Start, End
	printf("%s", "\nID");
	printf("%9s", "Start");
	printf("%9s", "End");
	printf("\n");
	printf("-------------------------\n");
	
	// print each block in list with while-loop, loop until end of list, advancing "current block" pointer 
	while(currentBlock != NULL){
        printf("%d", currentBlock->id);
        printf("%9d", currentBlock->startAdd);
        printf("%9d", currentBlock->endAdd);
        printf("\n");
        currentBlock = currentBlock->link;
	}
	printf("\n\n");
	return;
}


/********************************************************************/
void FirstFit() {
	// declare/initialize local variables
	int blockID = 0;
	int blockSize = 0;
	int currentHoleStart = 0;
	int currentHoleEnd = 0;
	int currentHoleSize = 0;
	
	// prompt for block id & block size
	printf("Enter Block ID: ");
	scanf("%d", &blockID);
	
	printf("Enter Block Size: ");
	scanf("%d", &blockSize);
	
	// if block size is larger than remaining memory, print message, return
	if (blockSize > rm_size){
	    printf("Block size is too big bro, do better.\n\n");
	    return;
	}
	
	// if block list is "empty", allocate new block, set fields for new block, link to block list, reduce remaining memory, print allocation table, return		
	if (block->link == NULL){
	    
	    // allocation of newBlock in case of empty list
	    struct node *newBlock = malloc(sizeof(*block));	 
	    
	    // field setting
	    newBlock->id = blockID;
	    newBlock->startAdd = 0;
	    newBlock->endAdd = blockSize;
	    rm_size = rm_size - blockSize;
	    
	    // setting next field of the main block to the actual first block
	    block->link = newBlock;
	    
	    // initializing the next field of the newBlock
	    newBlock->link = NULL;
	    
	    PrintTable();
	    return;
	}
	
	// initialize a currentBlock
	struct node *currentBlock1 = block;
	
	// while not end of list, loop
	while(currentBlock1 != NULL){
	    
	    // if duplicate id, print message, return
	    if(blockID == currentBlock1->id){
	        printf("Duplicate id bro choose another nnumber you haven't used before");
	        return;
	    }
	    
	    // traverse the currentBlock list
	    currentBlock1 = currentBlock1->link;
	}
	
    // initialize "current block" to compare hole
    struct node *currentBlock2 = block;
    
	// while not end of list, loop
	while (currentBlock2 != NULL){
	    
	    currentHoleStart = currentBlock2->endAdd;
	    
		//set values for start and end of current hole
		// the new ending address is the start address plus the size of the block
		if(currentBlock2->link != NULL){
		    currentHoleEnd = currentBlock2->link->startAdd;
		    
		}else{
		    currentHoleEnd = pm_size;
		}
		
		currentHoleSize = currentHoleEnd - currentHoleStart;
		
		// if block fits in hole, allocate new block, set fields for new block, link to block list, reduce remaining memory, print allocation table, return
		if (blockSize <= currentHoleSize){
		    struct node *niceBlock = malloc(sizeof(*block));
		    
		    niceBlock->id = blockID;
		    niceBlock->startAdd = currentHoleStart;
		    niceBlock->endAdd = currentHoleStart + blockSize;
		    
		    niceBlock->link = currentBlock2->link;
		    currentBlock2->link = niceBlock;
		    
		    rm_size = rm_size - blockSize;
		    PrintTable();
		    return;
		}
		
		currentBlock2 = currentBlock2->link;
	    
	}
	
	// if end of list reached, print message no fitting hole
	printf("There is no hole big enough to fit this block, sorry i guess? \n\n");
	
  	return;	
}


/***************************************************************/
void BestFit() {
	// declare/initialize local variables
	int blockID = 0;
	int blockSize = 0;
	int currentHoleStart = 0;
	int currentHoleEnd = 0;
	int currentHoleSize = 0;
	bool holeFound = false;
	int bestStart = 0;
	int bestHoleSize = INT_MAX;
	struct node *bestHole = NULL;
	
	// prompt for block id & block size
	printf("Enter Block ID: ");
	scanf("%d", &blockID);
	
	printf("Enter Block Size: ");
	scanf("%d", &blockSize);
	
	// if block size is larger than remaining memory, print message, return	
	if (blockSize > rm_size){
	    printf("Block size is bigger than remaining memory. lock in. \n\n");
	    return;
	}
	
	// if block list is "empty", allocate new block, set fields for new block, link to block list, reduce remaining memory, print allocation table, return
	if (block->link == NULL){
	    
	    // new block
	    struct node *newBlock = malloc(sizeof(*block));
	    
	    // new block fields
	    newBlock->id = blockID;
	    newBlock->startAdd = 0;
	    newBlock->endAdd = blockSize;
	    rm_size = rm_size - blockSize;
	    
	    // linking to block list
	    block->link = newBlock;
	    newBlock->link = NULL;
	    
	    // allocation table
	    PrintTable();
	    return;
	    
	}
	
	// initialize "current block" to compare hole
	struct node *currentBlock1 = block;
	
	// while not end of list, loop
	while(currentBlock1 != NULL){
	    
		//if duplicate id, print message, return
		if(blockID == currentBlock1->id){
		    printf("Block id is a duplicate. do better.\n\n");
		    return;
		}
		
		currentBlock1 = currentBlock1->link;
	}
	
	// initialize "current block" to compare hole
	struct node *currentBlock2 = block;
	
	// while not end of list, loop
	while (currentBlock2 != NULL){
	    
	    currentHoleStart = currentBlock2->endAdd;
	    
		//set values for start and end of current hole
		if(currentBlock2->link != NULL){
		    currentHoleEnd = currentBlock2->link->startAdd;
		    
		}else{
		    currentHoleEnd = pm_size;
		}
		
		currentHoleSize = currentHoleEnd - currentHoleStart;
		
        // if block fits in hole, set flag "at least one" fitting hole found
		if(blockSize <= currentHoleSize){
		    
		    // at least one
		    holeFound = true;
		
			// if current hole is smaller than best so far
			if(currentHoleSize < bestHoleSize){

				// set new value for "best so far", "best start", copy "best block" to current block		
			    bestHoleSize = currentHoleSize;
			    bestStart = currentHoleStart;
			    bestHole = currentBlock2;
			    
			}
			    
		}
		
		//advance "current block" pointer
		currentBlock2 = currentBlock2->link;
		
	}
	
    // if no hole was found large enough, print message, return
    if(!holeFound){
        printf("No hole was found. \n\n");
	    return;
	}
	
	// allocated new block, set fields for new block, link to block list, reduce remaining memory, print allocation table
    struct node *bestBlock = malloc(sizeof(*block));
    bestBlock->id = blockID;
    bestBlock->startAdd = bestStart;
    bestBlock->endAdd = bestStart + blockSize;
    
    bestBlock->link = bestHole->link;
    bestHole->link = bestBlock;
    
    rm_size -= blockSize;
    
    PrintTable();
	
	return; 
}


/***************************************************************/
void WorstFit() {
	// declare/initialize local variables
	int blockID = 0;
	int blockSize = 0;
	int currentHoleStart = 0;
	int currentHoleEnd = 0;
	int currentHoleSize = 0;
	bool holeFound = false;
	int worstStart = 0;
	int worstHoleSize = 0;
	struct node *worstHole = NULL;
	
	// prompt for block id & block size
	printf("Enter block id: ");
	scanf("%d", &blockID);
	
	printf("Enter block size: ");
	scanf("%d", &blockSize);
	
	// if block size is larger than remaining memory, print message, return	
	if (blockSize > rm_size){
	    printf("Block size is bigger than remaining memory. lock in. \n\n");
	    return;
	}
	
	// if block list is "empty", allocate new block, set fields for new block, link to block list, reduce remaining memory, print allocation table, return
	if (block->link == NULL){
	    
	    // new block
	    struct node *newBlock = malloc(sizeof(*block));
	    
	    // new block fields
	    newBlock->id = blockID;
	    newBlock->startAdd = 0;
	    newBlock->endAdd = blockSize;
	    rm_size = rm_size - blockSize;
	    
	    // linking to block list
	    block->link = newBlock;
	    newBlock->link = NULL;
	    
	    // allocation table
	    PrintTable();
	    return;
	    
	}
	
	// initialize "current block" to compare hole
	struct node *currentBlock1 = block;
	
	// while not end of list, loop
	while(currentBlock1 != NULL){
	    
		//if duplicate id, print message, return
		if(blockID == currentBlock1->id){
		    printf("Block id is a duplicate. do better.\n\n");
		    return;
		}
		
		currentBlock1 = currentBlock1->link;
	}
	
	// initialize "current block" to compare hole
	struct node *currentBlock2 = block;
	
	// while not end of list, loop
	while (currentBlock2 != NULL){
	    
	    currentHoleStart = currentBlock2->endAdd;
	    
		//set values for start and end of current hole
		if(currentBlock2->link != NULL){
		    currentHoleEnd = currentBlock2->link->startAdd;
		    
		}else{
		    currentHoleEnd = pm_size;
		}
		
		currentHoleSize = currentHoleEnd - currentHoleStart;
	
		// if block fits in hole, set flag "at least one" fitting hole found
	    if(blockSize <= currentHoleSize){
	        
	        // at least one
	        holeFound = true;
	        
			// if current hole is larger than worst so far
	        if(currentHoleSize > worstHoleSize){
	            
				// set new value for "worst so far", "worst start", copy "worst block" to current block
				worstHoleSize = currentHoleSize;
				worstStart = currentHoleStart;
				worstHole = currentBlock2;
				
	        }
	    }
		//advance "current block" pointer
        currentBlock2 = currentBlock2->link;
    
    }
    
    // if no hole was found large enough, print message, return
	if(!holeFound){
        printf("No hole was found. \n\n");
	    return;
	}
	
	// allocated new block, set fields for new block, link to block list, reduce remaining memory, print allocation table
	struct node *worstBlock = malloc(sizeof(*block));
    worstBlock->id = blockID;
    worstBlock->startAdd = worstStart;
    worstBlock->endAdd = worstStart + blockSize;
    
    worstBlock->link = worstHole->link;
    worstHole->link = worstBlock;
    
    rm_size -= blockSize;
    
    PrintTable();
	
	return; 
}


/********************************************************************/
void Deallo() {
	// declare/initialize local variables
	int blockID = 0;
	int blockSize = 0;
	
	// prompt for block id
	printf("Enter Block ID: ");
	scanf("%d", &blockID);
	
	// initialize "current block"
	struct node *currentBlock = block->link;
	struct node *previousBlock = block;
	
	// while id not found and end of block list not reached
	while(currentBlock != NULL && blockID != currentBlock->id){
		
		// advance "previous block" pointer and "current block" pointer
	    previousBlock = currentBlock;
	    currentBlock = currentBlock->link;
	}
	
	// if "current block" is NULL, print message id not found
	if(currentBlock == NULL){
	    printf("That id was not found.");
	    
	}else{

	    // else remove block, adjusting "previous block" pointer around it, increment remaining memory with block size, free block with matching id, print allocation table 
	    blockSize = currentBlock->endAdd - currentBlock->startAdd;
	    rm_size += blockSize;
	    
	    previousBlock->link = currentBlock->link;
	    free(currentBlock);
	    PrintTable();
	}
	
	return;
}


/********************************************************************/
void Defrag() {
	// declare/initialize local variables
	int start = 0;
	int end = 0;
	int blockSize = 0;
	
	// initialize "current block"
	struct node *currentBlock = block->link;
	struct node *previousBlock = block;
	
	// while end of block list not reached
	while (currentBlock != NULL){
	    
	    
		// adjust start and end fields of each block, compacting together
        blockSize = currentBlock->endAdd - currentBlock->startAdd;
        
        currentBlock->startAdd = previousBlock->endAdd;
        currentBlock->endAdd = blockSize + currentBlock->startAdd;
        
        previousBlock = currentBlock;
        currentBlock = currentBlock->link;
	
	}
	
	//print allocation table
	PrintTable();
	
	return;
}


/********************************************************************/
void Recurr(struct node *node) {
	// if node is NULL return
	if(node == NULL){
	    return;
	}
	else{
	    // else call self on link field of node, free node
	    Recurr(node->link);
	    free(node);
	}
	
	return;
}


//*************************************************************
int main() {
	// declare local vars 
	int choice;
	
	// while user has not chosen to quit
	do {
		// print menu of options
		printf("Hole-Fitting Algorithms\n");
		printf("-------------------------\n");
		printf("1) Enter Parameters\n");
		printf("2) Allocate memory for block using First-fit\n");
		printf("3) Allocate memory for block using Best-fit\n");
		printf("4) Allocate memory for block using Worst-fit\n");
		printf("5) Deallocate memory for block\n");
		printf("6) Defragment memory\n");
		printf("7) Quit Program\n\n");
		
		// prompt for menu selection
        printf("Enter Selection: ");
        scanf("%d", &choice);
		
		// call appropriate procedure based on choice--use switch statement or series of if, else if, else statements 	
	    switch (choice){
	        case 1:
	            ParamEnter();
	            break;
            case 2:
	            FirstFit();
	            break;
            case 3:
                BestFit();
                break;
            case 4:
                WorstFit();
                break;
            case 5:
                Deallo();
                break;
            case 6:
                Defrag();
                break;
            case 7:
                Recurr(block->link);
                break;
            default:
                printf("Please enter a valid option...");
                break;
	    }
	    
    // while loop
	} while (choice != 7);
	
	return 1; //indicates success 

} // end of procedure 
