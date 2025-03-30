#include "Header.h"

// Initialize the system
void initialize_system(int Uno[][2], int Dos[][2], int Tres[][2], bool* turn, bool* go) {
	int i, j, initialized=1;
	
	// Ensure sets are empty
	for (i=0; i<MAX_POSITIONS; i++) {
        for (j=0; j<2; j++) {
            if (Uno[i][j]!= 0||Dos[i][j]!= 0||Tres[i][j]!= 0) {
                initialized=0;
            }
        }
    }
	
    *turn=true; 
    *go=false; 
    
	// Print messages based on the initialization status.
	if(initialized){
		printf("System initialized.\n");
		printf("Uno, Dos, Tres are empty.\n");
	}
	
	// Print the current values of turn and go.
    if(*turn)
		printf("turn = true\n");
	else
		printf("turn = false\n");

	if(*go)
		printf("go = true\n");
	else
		printf("go = false\n");
}

//Calculate Set Size
int calculate_size(int Set[][2]){
    int i;
	int count=0; // Variable to count the number of elements in the set
	
    for (i=0; i<MAX_POSITIONS; i++) {
		// Check if both elements in the current row are non-zero
        if (Set[i][0]!=0&&Set[i][1]!=0){
            count++;
        }
    }
	
    return count;
}

//Uno U Tres
int
uno_union_tres(int Uno[][2], int Tres[][2], int Union[][2], int uno_size, int tres_size){
	int i, j, k;
	int UNION=0; // Index to keep track of the position in the Union array
	int found=0; // Flag to check if an element from Tres is in Uno
	
	// Add all elements from the Uno set to the Union set.
	for(i=0; i<uno_size; i++){
		Union[UNION][0]=Uno[i][0];
		Union[UNION][1]=Uno[i][1];
		UNION++;
	}
	
	// Add elements from the Tres set to the Union set if they are not already in Uno.
	for(j=0; j<tres_size; j++){
		found=0;// Assume the element from Tres is not in Uno initially
		
		for(k=0; k<uno_size; k++){
			if(Uno[k][0]==Tres[j][0]&&Uno[k][1]==Tres[j][1])
				found=1; // Element from Tres is found in Uno
		}
		
		if(!found){ // If the element from Tres is not in Uno, add it to Union
			Union[UNION][0]=Tres[j][0];
			Union[UNION][1]=Tres[j][1];
			UNION++;
		}
	}
	
	return UNION;
}

//F=P-(Uno U Tres)
int
UpdateF(int P[][2], int Uno[][2], int Tres[][2], int F[][2]){
	int i, j, k;
	int index=0;
	int found=0;
	int shift=0;
	int union_size, uno_size, tres_size;
	int Union[2*MAX_POSITIONS][2];
	
	//Calculate the sizes of Uno and Tres
	uno_size=calculate_size(Uno);
	tres_size=calculate_size(Tres);
	
	// Compute the union of Uno and Tres
	union_size=uno_union_tres(Uno, Tres, Union, uno_size, tres_size);
	
	// Copy all elements from P to F
	for(i=0; i<MAX_POSITIONS; i++){
		F[index][0]=P[i][0];
		F[index][1]=P[i][1];
		index++;
	}
	
	// Remove elements from F that are in the union of Uno and Tres
	for(j=0; j<index; j++){
		found=0;
		// Check if the current element in F is in the union
		for(k=0; k<union_size; k++){
			if(F[j][0]==Union[k][0]&&F[j][1]==Union[k][1])
				found=1;
		}
		
		if(found){
			//Shift element to the left to remove current element
			for (shift=j; shift<index-1; shift++) {
				F[shift][0] = F[shift+1][0];
				F[shift][1] = F[shift+1][1];
				F[shift+1][0] = 0;
				F[shift+1][1] = 0;
			}
			
			// Clear the last position
            F[index - 1][0] = 0;
            F[index - 1][1] = 0;
			
			index--;
			j--;
		}
	}
	
	return index;
}

//check if set is an element of W
int
is_in_W(int Set[][2], int W[][4][2]){
	int i, j, k;
	int flag=0; // Flag to indicate if the set is in W
	int count=0; // Count of matching positions
	
	// Loop through W
	for(i=0; i<4; i++){
		count=0;
		// Loop through each position of W
		for(j=0; j<4; j++){
			// Loop through each element in the Set being checked
			for(k=0; k<MAX_POSITIONS; k++){
				if(W[i][j][0]==Set[k][0]&&W[i][j][1]==Set[k][1])
					count++;
			}
		}
		if(count==4)
			flag=1;
	}
	
	return flag;
}

//check if position is an element of F
int
element_of_F(int pos[], int F[][2]){
	int i;
	int flag=0; // Flag to indicate if the position is in F
	int size;
	
	size=calculate_size(F);
	
	// Loop through each element of the set F to check for a match
	for(i=0; i<size; i++){
		if(F[i][0]==pos[0]&&F[i][1]==pos[1])
			flag=1;
	}
	
	return flag;
}

//check if position is an element of Uno U Tres
int
element_of_uno_union_tres(int Uno[][2], int Tres[][2], int pos[]){
	int uno_size, tres_size, union_size;
	int Union[2*MAX_POSITIONS][2];
	int i;
	int flag=0;// Flag to indicate if the element is in the union
	
	uno_size=calculate_size(Uno);
	tres_size=calculate_size(Tres);
	// Compute the union of Uno and Tres
	union_size=uno_union_tres(Uno, Tres, Union, uno_size, tres_size);//Uno U Tres
	
	// Search for the position in the union array
	for(i=0; i<union_size; i++){
		if(Union[i][0]==pos[0]&&Union[i][1]==pos[1])
			flag=1;
	}
	
	return flag;
}

//add position to set
void
add_to_set(int Set[][2], int pos[]){
	int size;
	
	size=calculate_size(Set);
	
	Set[size][0]=pos[0];
	Set[size][1]=pos[1];
}

//subtract position from set
void
subtract_from_set(int Set[][2], int pos[]){
	int i, shift;
	int size;
	
	size=calculate_size(Set);
	
	for (i=0; i<size; i++) {
		
        if (pos[0]==Set[i][0] && pos[1]==Set[i][1]) {
			// Shift elements to the left to remove the element
			
			for (shift=i; shift<size-1; shift++) {
				Set[shift][0] = Set[shift+1][0];
				Set[shift][1] = Set[shift+1][1];
				Set[shift+1][0] = 0;
				Set[shift+1][1] = 0;
			}
			
			// Clear the last position
            Set[size - 1][0] = 0;
            Set[size - 1][1] = 0;
			
			size--;
			i--;
		}
    }
}

//check if over
void
check_if_over(bool* over, int Uno[][2], int Tres[][2], int W[][4][2], int F_size){
	// Check if Uno won
    if (calculate_size(Uno)==4&&is_in_W(Uno, W)) {
        *over = true;
        return;
    }
    // Check if Tres won
    if (calculate_size(Tres)==4&&is_in_W(Tres, W)) {
        *over = true;
        return;
    }
    // Check if Dos won (no moves left n no one else won)
    if (F_size == 0) {
        *over = true;
    }
}

//visualize board
void
board(int Uno[][2], int Tres[][2]) {
    int board[4][4] = {0};
    int uno_size = calculate_size(Uno);
    int tres_size = calculate_size(Tres);
	int i, j, x, y;

    // Mark positions of Uno on the board
    for (i = 0; i < uno_size; i++) {
        if(Uno[i][0]!=0&&Uno[i][1]!=0){
			x = Uno[i][0] - 1;
			y = Uno[i][1] - 1;
			board[x][y] = 1;
		}
    }

    // Mark positions of Tres on the board
    for (i = 0; i < tres_size; i++) {
		if(Tres[i][0]!=0&&Tres[i][1]!=0){
			x = Tres[i][0] - 1;
			y = Tres[i][1] - 1;
			if (board[x][y] == 0) {
				board[x][y] = 2;
			}
		}
    }

    // Print the board
	printf("\n");
	printf("    1   2   3   4 \n");  // Print x coordinates at the top
    printf("  +---+---+---+---+\n");
    for (i = 0; i < 4; i++) {
		printf("%d ", i+1);  // Print y coordinate for each row
        for (j = 0; j < 4; j++) {
            if (board[j][i] == 0) {
                printf("|   ");
            } else if (board[j][i] == 1) {
                printf("| U ");
            } else {
                printf("| T ");
            }
        }
        printf("|\n");
        printf("  +---+---+---+---+\n");
    }
}
	