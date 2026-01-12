#include <stdio.h>
#include <stdlib.h>
 
#define N 9
int zingsnio_numeris = 1;
int deepness = 0;

void readSudokuFromFile(char *filename, int grid[N][N]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%d", &grid[i][j]) != 1) {
                printf("Error reading file %s\n", filename);
                fclose(file);
                exit(1);
            }
        }
    }
    fclose(file);
}

void copYGrid(int source[N][N], int destination[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            destination[i][j] = source[i][j];
        }
    }
}


void print(int arr[N][N]) {
	printf(" Y ^");
	printf("\n   |");
	printf("\n ");
	int n = 9;
    for (int i = 0; i < N; i++, --n) {
		printf("%d | ", n);
        for (int j = 0; j < N; j++){
			printf("%d ",arr[i][j]);
			if (j == 2 || j == 5)
				printf(" ");
		}
		if (i == 2 || i == 5)
			printf("\n   |");
        printf("\n ");
	
    }
	printf("  ----------------------> X");
	printf("\n     1 2 3  4 5 6  7 8 9\n");
}

 
// Checks whether it will be legal  
// to assign num to the
// given row, col
int isSafe(int grid[N][N], int row, int col, int num) {
 
	printf("\n%6d) ", zingsnio_numeris++);   
		
	for(int i = 0; i < deepness; ++i)
		printf("-");

	printf(" X=%d; ", col+1);
	printf("Y=%d. ", 9-row);
	//printf("Bandomas skaicius %d. Tikrinama eilute: ", num);
	printf("Bandomas skaicius %d. ", num);
    // Check if we find the same num 
    // in the similar row , we return 0
    for (int X = 0; X <= 8; X++) {
        if (grid[row][X] == num) {
			printf("FAIL.");
            return 0;
		}
	}
    // Check if we find the same num in the 
    // similar column , we return 0
   
	for (int X = 0; X <= 8; X++) {
        if (grid[X][col] == num) {
			printf("FAIL.");
            return 0;
		}
	}	
	
    // Check if we find the same num in the 
    // particular 3*3 matriX, we return 0
    int startRow = row - row % 3;
	int startCol = col - col % 3;
   
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
				printf("FAIL.");
                return 0;
			}
		}
	}
	
	printf("GERAI. Skaicius %d issaugotas.", num);
    return 1;
}
 
/* Takes a partiallY filled-in grid and attempts
to assign values to all unassigned locations in
such a waY to meet the requirements for
Sudoku solution (non-duplication across rows,
columns, and boXes) */
int solveSudoku(int grid[N][N], int row, int col) {

    // Check if we have reached the 8th row 
    // and 9th column (0
    // indeXed matriX) , we are 
    // returning true to avoid
    // further backtracking
    if (row == N - 1 && col == N) {
        return 1;
	}
    //  Check if column value  becomes 9 ,
    //  we move to neXt row and
    //  column start from 0
    if (col == N) {
        row++;
        col = 0;
    }
   
    // Check if the current position 
    // of the grid alreadY contains
    // value >0, we iterate for neXt column
    if (grid[row][col] > 0) {
		printf("\n%6d) ", zingsnio_numeris++); 
		
		for(int i = 0; i < deepness; ++i)
			printf("-");
		
		printf(" X=%d; ", col+1);
		printf("Y=%d. ", 9-row);	
		
		
		printf("Langelis uzimtas skaiciumi %d.", grid[row][col]);
		
		if (col+1 == 9) {
			if(!(col+1 == 9 && 9-row == 1))
				printf(" Pereinama prie sekancio skaiciaus zemesneje eiluteje.");
		}
		else {
			printf(" Pereinama prie sekancio skaiciaus eiluteje.");
		}
		
        return solveSudoku(grid, row, col + 1);
	}
    for (int num = 1; num <= N; num++) {
        
        // Check if it is safe to place 
        // the num (1-9)  in the
        // given row ,col  ->we move to neXt column
        if (isSafe(grid, row, col, num)==1) {
            /* assigning the num in the 
               current (row,col)
               position of the grid
               and assuming our assigned num 
               in the position
               is correct     */
			   
            grid[row][col] = num;
           
			++deepness;
            //  Checking for neXt possibilitY with neXt
            //  column
            if (solveSudoku(grid, row, col + 1)==1)
                return 1;
				
			printf(" BACKTRACK");	
			--deepness;
        }
       
        // Removing the assigned num ,
        // since our assumption
        // was wrong , and we go for neXt 
        // assumption with
        // diff num value
		
        grid[row][col] = 0;
    }
    return 0;
}
 
int main() {
	
	int gridIsSolvable = 0;
	//char *data_file_name = "duom1_nuliai_Klimasevski_2024_03_26.txt";
	//char *data_file_name = "duom2_lengvas_Klimasevski_2024_03_26.txt";
	//char *data_file_name = "duom3_vidutinis_Klimasevski_2024_03_26.txt";
	//char *data_file_name = "duom4_sunkus_Klimasevski_2024_03_26.txt";
	//char *data_file_name = "duom5_neisprendziamas_Klimasevski_2024_03_26.txt";
	
	char *data_file_name = "Sadauskas_duom1_20230329.txt";
	
	
	
	//char *out_file_name = "uzd_2_protokolas_duom1_nuliai_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom2_lengvas_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom3_vidutinis_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom4_sunkus_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom5_neisprendziamas_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom5_neisprendziamas_Klimasevski_20240326.txt";
	
	
	char *out_file_name = "uzd_2_protokolas_duom1_Sadauskas_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom2_Sadauskas_Klimasevski_20240326.txt";
	//char *out_file_name = "uzd_2_protokolas_duom3_Sadauskas_Klimasevski_20240326.txt";
	
	
	FILE *out_f_ptr;
	
	out_f_ptr = freopen(out_file_name, "w+", stdout);
	int grid[N][N];
	int start_grid[N][N];
	
	readSudokuFromFile(data_file_name, grid);
	copYGrid(grid, start_grid);
	
	
	printf("2 uzduotis. 8 variantas. A. Klimasevski. 1 kursas. 5 grupe. 1 pogrupis.");
	
	printf("\n\nSalyga. Sudoku. Parasyti programa, isprendziancia Sudoku.");
	
	printf("\n\nVeikimas. Algoritmas pradeda nuo langelio X=1, Y=1 ir keliauja iki eilutes galo X=9.\nTaip pereinamaos visos eilutes iki kol yra pasiekiamas langelis X=9, Y=9. \nJei sprendinys rastas, programa baigiasi.");
	
	printf("\n\n\nPIRMA DALIS. Duomenys.");
	
	printf("\n\n   Duomenu failo pavadinimas: \"%s\".", data_file_name);
	
	printf("\n   Nuskaityti pradiniai duomenys:\n\n");
	print(grid);

	
	printf("\n\nANTRA DALIS. Protokolas.\n");
	
	
	gridIsSolvable = solveSudoku(grid, 0, 0);
	
	
    if (gridIsSolvable) {
		printf("\n\tSprendinys rastas.");
		printf("\n\n\nTRECIA DALIS. Rezultatas.");
	
		printf("\n\n   Sudoku issprendziamas.\n   Bandymu skaicius: %d.\n", zingsnio_numeris-1);
		printf("\n   Pradiniai duomenys:\n\n");
		print(start_grid);
		
		printf("\n\n   Sprendinys:\n\n");
		print(grid);
		
	} else {
		printf("\n   Sprendinys nerastas.");
		printf("\n\n\nTRECIA DALIS. Rezultatas.\n");
		
		printf("\n   Sudoku neisprendziamas.");
		printf("\n   Pradiniai duomenys:\n\n");
		print(start_grid);
 
	}
	printf("\n\n");
	
	fclose(out_f_ptr);
	
    return 0;

}