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
				printf("Chosen X Position: ");
				scanf("%d", &pos[0]);
				printf("Chosen Y Position: ");
				scanf("%d", &pos[1]);
				
				if(pos[0]>4||pos[0]<1||pos[1]>4||pos[1]<1){
					printf("\nINVALID INPUT!!!\n");
				}
			}while(pos[0]>4||pos[0]<1||pos[1]>4||pos[1]<1);
		
			if(turn&&go&&element_of_F(pos, F)==1){
				add_to_set(Uno, pos);
				turn=!turn;
				go=!go;
			}
			else if(!turn&&element_of_uno_union_tres(Uno, Tres, pos)==1){
				subtract_from_set(Uno, pos);		
				subtract_from_set(Tres, pos);
				turn=!turn;
			}
			else if(turn&&!go&&element_of_F(pos, F)==1){
				add_to_set(Tres, pos);
				go=!go;
			}
			
			board(Uno, Tres);
			check_if_over(&over, Uno, Tres, W, F_size);
			
		}while(!over);
			
    return 0;
}

