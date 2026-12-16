// Assignment 1 - Process Creation Hierarchy 

#include <stdio.h>
#include <stdlib.h>

// Define structures and global variables
struct node {
    int parent;
	int first_child;
	int younger_sibling;
	int older_sibling;
}*pcb = NULL;

int MAX;

//*************************************************************
void printTable() {
    
	// Declare local variables 
	printf("\nPCB Table:\n");
	printf("Index\tParent\tFirst\tYounger\tOlder\n");
	printf("------------------------------------------\n");
	// For each existing pcb, print valid fields 
	if (MAX > 0) {
		for (int i = 0; i < MAX; i++) {
			if (pcb[i].parent != -1) {
				printf("%d\t", i);
				printf("%d\t", pcb[i].parent);
				printf("%d\t", pcb[i].first_child);
				printf("%d\t", pcb[i].younger_sibling);
				printf("%d\n", pcb[i].older_sibling);
				printf("\n");
			}
		}
	}

	return;
}

//*************************************************************
void Option1() {

	// Declare local variables
	// Prompt for maximum number of processes
	MAX = 0;
	printf("Enter the maximum number of processes: ");
	scanf("%d", &MAX);
	// Allocate memory for dynamic array of pcb's
	pcb = (struct node*)malloc(MAX * sizeof(struct node));
	// Initialize fields of pcb[0]
	// Intitialize all other pcbs' parent, first_child, younger_sibling, older_sibling to -1
	// Print pcb table 
	for (int i = 0; i < MAX; i++) {
		pcb[i].parent = -1;
		pcb[i].first_child = -1;
		pcb[i].younger_sibling = -1;
		pcb[i].older_sibling = -1;
	}
	pcb[0].parent = 0;
	printTable();

	return;
}

//*************************************************************
void Option2() {
    
    // Declare local variables
	int p = 0;
	int q = -1;

	// Prompt for the parent pcb index
	printf("Enter the parent process index: ");
	scanf("%d", &p);

	// Search for the next unused pcb index q
	// Record the nparent pcb index p in pcb[q]
	// Initialize the first_child & younger_sibling of pcb[q]
	for (int i = 0; i < MAX; i++) {
		if (pcb[i].parent == -1) {
			q = i;
			break;
		}
	}
	pcb[q].parent = p;
	pcb[q].first_child = -1;
	pcb[q].younger_sibling = -1;
	pcb[q].older_sibling = -1;

	// Check if parent pcb has no first child--if so, set fields appropriately
	// Else, search for appropriate available spot for next child, set fields appropriately
	if (pcb[p].first_child == -1) {
		pcb[p].first_child = q;
	}
	else {
		int current = pcb[p].first_child;

		while (pcb[current].younger_sibling != -1) {
			current = pcb[current].younger_sibling;
		}
		pcb[current].younger_sibling = q;
		pcb[q].older_sibling = current;
	}

	// Print pcb table
	printTable();

	return;
}

//*************************************************************
void Destroy(int parameter) {

	// If the formal parameter is -1, return  
	// Else:
	// Call this procedure on the current pcb's younger sibling
	// Call this procedure on the current pcb's first child
	// Set all fields to invalid 
    if (parameter == -1){
        return;
    }
    
    Destroy(pcb[parameter].younger_sibling);
    
    Destroy(pcb[parameter].first_child);
    
    pcb[parameter].parent = -1;
    pcb[parameter].first_child = -1;
    pcb[parameter].younger_sibling = -1;
    pcb[parameter].older_sibling = -1;
}

//*************************************************************
void Option3() {

	// Declare local variables
	// Prompt for the parent pcb index p
	int p;
	printf("Enter the process whose descendants are to be destroyed: ");
	scanf("%d", &p);
	
	// Call recursive procedure on pcb[p]'s first child
	Destroy(pcb[p].first_child);
	
	// Set pcb[p]'s first child to invalid
	pcb[p].first_child = -1;
	
	// Print pcb table
    printTable();

	return;
}

//*************************************************************
void Option4() {

	// If the dynamic array "pcb" is not NULL, free the memory
	if (pcb != NULL){
	    free(pcb);
	}

	return;
}

//*************************************************************
int main()
{
    // Declare local variables 
// Until the user quits, print the menu, prompt for the menu choice, call the appropriate procedure 
int choice = 0;
do{
	choice = 0;
	printf("\nProcess Creation and Destruction\n");
	printf("------------------------------------------\n");
	printf("1) Enter Parameters\n");
	printf("2) Create a Child Process\n");
	printf("3) Destroy all Descendants of a Process\n");
	printf("4) Quit Program and Free Memory\n");
	printf("\nEnter your choice: ");
	scanf("%d", &choice);
	switch (choice) {
		case 1:
			Option1();
			break;
		case 2:
			Option2();
			break;
		case 3:
			Option3();
			break;
		case 4:
		    Option4();
			break;
		default:
			printf("Invalid choice. Please try again.\n");
			break;
	};
	printf("\n");
} while (choice != 4);

    return 0;
}
