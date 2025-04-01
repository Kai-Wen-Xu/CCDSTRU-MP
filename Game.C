#include "Functions.c"


int main() {
	
		int P[16][2]={{1,1}, {1,2}, {1,3}, {1,4}, 
					  {2,1}, {2,2}, {2,3}, {2,4}, 
					  {3,1}, {3,2}, {3,3}, {3,4}, 
					  {4,1}, {4,2}, {4,3}, {4,4}};
		bool turn, go, over=false;
		int Uno[MAX_POSITIONS][2]={0};
		int Dos[MAX_POSITIONS][2]={0};
		int Tres[MAX_POSITIONS][2]={0};
		int F[MAX_POSITIONS][2]={0};
		int F_size;
		int W[4][4][2]={{{1,1}, {1,2}, {1,3}, {1,4}},
						{{1,1}, {2,2}, {3,3}, {4,4}},
						{{1,4}, {2,3}, {3,2}, {4,1}},
						{{4,1}, {4,2}, {4,3}, {4,4}}};
			
	//System initialization
		initialize_system(Uno, Dos, Tres, &turn, &go);
		
	//System states and behavior
		int pos[2]={0, 0};
		
		do{
			pos[0]=0;
			pos[1]=0;
			F_size=UpdateF(P, Uno, Tres, F); 
			
			do{
				printf("\n");
				if (turn && !go) {
					printf("Tres's turn - add position (x y): ");
				} else if (turn && go) {
					printf("Uno's turn - add position (x y): ");
				} else {
					printf("\nDos's turn - remove position (x y)\n");
					printf("Occupied positions:\n");
					printf("Uno: ");
					for(int i = 0; i < calculate_size(Uno); i++) {
						printf("(%d,%d) ", Uno[i][0], Uno[i][1]);
					}
					printf("\nTres: ");
					for(int i = 0; i < calculate_size(Tres); i++) {
						printf("(%d,%d) ", Tres[i][0], Tres[i][1]);
					}
					printf("\nEnter coordinates to remove: ");
				}
				//userinput
    			scanf("%d %d", &pos[0], &pos[1]);
				
				if(pos[0]>4||pos[0]<1||pos[1]>4||pos[1]<1){
					printf("coordinates should be between 1 & 4\n");
					continue;  //skip invalid input immediately
				}

				if(!turn && !element_of_uno_union_tres(Uno, Tres, pos)) {
					printf("Error: Position (%d,%d) is not occupied!\n", pos[0], pos[1]);
					printf("Press Enter to try again...");
					while(getchar() != '\n'); //Clear inputs
					getchar(); //Wait Enter key
					continue;
				}
				else if(turn&&go&&!element_of_F(pos, F)){
					printf("Error: Position (%d,%d) is occupied!\n", pos[0], pos[1]);
					printf("Press Enter to try again...");
					while(getchar() != '\n'); //Clear inputs
					getchar(); //Wait Enter key
					continue;
				}
				else if(turn&&!go&&!element_of_F(pos, F)){
					printf("Error: Position (%d,%d) is occupied!\n", pos[0], pos[1]);
					printf("Press Enter to try again...");
					while(getchar() != '\n'); //Clear inputs
					getchar(); //Wait Enter key
					continue;
				}
			}while(pos[0]>4||pos[0]<1||pos[1]>4||pos[1]<1);
		
			if(turn&&go&&element_of_F(pos, F)){
				add_to_set(Uno, pos);
				turn=!turn;
				go=!go;
			}
			else if(!turn&&element_of_uno_union_tres(Uno, Tres, pos)){
				subtract_from_set(Uno, pos);		
				subtract_from_set(Tres, pos);
				turn=!turn;
			}
			else if(turn&&!go&&element_of_F(pos, F)){
				add_to_set(Tres, pos);
				go=!go;
			}
			
			board(Uno, Tres);
			F_size=UpdateF(P, Uno, Tres, F); 

			check_if_over(&over, Uno, Tres, W, F_size);
			if (over) {
				if (calculate_size(Uno)==4&&is_in_W(Uno, W)) {
					printf("\nGAME OVER - Uno wins!\n");
				} 
				else if (calculate_size(Tres)==4&&is_in_W(Tres, W)) {
					printf("\nGAME OVER - Tres wins!\n");
				}
				else if (F_size==0) {
					printf("\nGAME OVER - Dos wins!\n");
				}
			}
		}while(!over);
			
    return 0;
}

