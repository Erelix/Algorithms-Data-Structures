#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MAX_SIZE_STACK 20 
#define MAX_SIZE_GROUP 3 

int number_of_patients = 0;
int number_of_psychiatrists = 0;

typedef struct Patient{
	int number;
	int waiting;
	int time_left;
	int group_b;
	int has_been;
	int till_next_time;
	int psychiatrist_num;
	int session_num;
	int out;
}Patient;

typedef struct Psychiatrist{
	int number;
	int waiting;
	int group_b;
	int patients_num[MAX_SIZE_GROUP];
}Psychiatrist;




typedef struct StackPat {
    Patient patients[MAX_SIZE_STACK];
    int top; // Index of the top element
} StackPat;

typedef struct StackPsy {
    Psychiatrist psychiatrists[MAX_SIZE_STACK];
    int top; // Index of the top element
} StackPsy;

void initializeSPat(StackPat *stack) {
    stack->top = -1; // Initialize top as -1 to indicate an empty stack
}

void initializeSPsy(StackPsy *stack) {
    stack->top = -1; // Initialize top as -1 to indicate an empty stack
}


int isEmptySPat(StackPat *stack) {
    return stack->top == -1;
}

int isEmptySPsy(StackPsy *stack) {
    return stack->top == -1;
}

void pushPat(StackPat *stack, Patient patient) {
    stack->top++; // Move the top pointer up
    stack->patients[stack->top] = patient; // Add the patient to the stack
}

void pushPsy(StackPsy *stack, Psychiatrist psychiatrist) {
    stack->top++; // Move the top pointer up
    stack->psychiatrists[stack->top] = psychiatrist; // Add the patient to the stack
}
void printPatientDetails(Patient patient) {
    printf("Number: %d\n", patient.number);
    printf("Waiting: %d\n", patient.waiting);
    printf("Time left: %d\n", patient.time_left);
    printf("Group: %d\n", patient.group_b);
    printf("Has been: %d\n", patient.has_been);
    printf("Psychiatrist number: %d\n\n", patient.psychiatrist_num);
}

/*
Patient pop(StackPat *stack) {
    if (isEmpty(stack)) {
        printf("Error: Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    Patient poppedPatient = stack->patients[stack->top]; // Get the top patient
    stack->top--; // Move the top pointer down
    return poppedPatient;
}
*/

int coinFlip (int chance) {
	int rez = rand() % 100;
	if (rez < chance)
		return 1;
	else 
		return 0;
}

void printStackPat(StackPat *stack) {

    printf("Patients in the stack:\n");
    for (int i = 0; i <= stack->top; i++) {
        Patient currentPatient = stack->patients[i];
        printf("Patient %d: number=%d, waiting=%d, time_left=%d, group_b=%d\n", i + 1, currentPatient.number, currentPatient.waiting, currentPatient.time_left, currentPatient.group_b);
    }
}

int checkForAvailableIndPsy(StackPsy *stack){
	for (int i = 0; i <= stack->top; i++) {
        Psychiatrist *currentPsychiatrist = &stack->psychiatrists[i];
        if (currentPsychiatrist->waiting == 1 && currentPsychiatrist->group_b == 0) {
            return 0;
        }
    }
    return 1;
}

int checkForAvailableGrpPsy(StackPsy *stack){
	for (int i = 0; i <= stack->top; i++) {
        Psychiatrist *currentPsychiatrist = &stack->psychiatrists[i];
        if (currentPsychiatrist->waiting == 1 && currentPsychiatrist->group_b == 1) {
            return 0;
        }
    }
    return 1;
}

int main(){
	int group_size_new = 3;
	int group_size_old = 3;
	int group_therapy_ses_len = 3;
	int indiv_therapy_ses_len = 2;
	int unexpected_healing_chance = 50;
	int unexpected_healing_session = 70;
	int new_pacient_chance = 40;
	int new_p_choosing_group_t_chance = 50;
	int till_next_time_time = 2;
	int ind_therapy_cost = 200;
	int group_therapy_cost = 200;
	int simulation_len = 20;
	
	int indiv_session_num = 2;
	int group_session_num = 2;
	
	int create_new_patient;
	srand(time(NULL));  
	
	StackPat stackPat;
	StackPsy stackPsy;
	
    initializeSPat(&stackPat);
    initializeSPsy(&stackPsy);
	
	
	printf("3 uzduotis. 10 variantas. A. Klimasevski. 1 kursas. 5 grupe. 1 pogrupis.");
	
	printf("\n\nSalyga. Apsilankymas pas psichologa.");
	printf("\n\nKonsultacijas teikia keli psichologai. Dalis ju (N) formuoja grupes is K zmoniu (grupines terapijos trukme GrT valandu). Kiti (M) priima pacientus individualiai terapijai (trukme InT valandu). Kiekvienas naujai atejes pacientas (naujo paciento pasirodymo tikimybe P1, pakartotinai pacientai ateina po tam tikro laiko D) gali pasirinkti individualia terapija (su tikimybe P3) ar grupine terapija (su tikimybe 1–P3). Kol susirenka grupe grupinei terapijai, i ja pretenduojantys pacientai turi laukti. Pakartotinai ateje pacientai pas savo psichologa gali rinktis ir mazesnemis grupemis, taciau negali eiti kartu su naujokais. Individualus pacientai sveiksta greiciau nei grupiniai (jiems butina maziau terapiju). Taciau pasitaiko isimciu, kai grupiniai pacientai (tikimybe P2) pasveiksta per H procentu butinu grupiniu terapiju. Individuli terapija kainuoja InK euru, grupine GrK euru.");
	
	printf("\n\n\nPIRMA DALIS. Duomenys.");
	
	printf("\n...");
	
	printf("\n\nANTRA DALIS. Protokolas.\n");
	
	for (int simulation_i = 0; simulation_i <= simulation_len; ++simulation_i) {
		
		printf("\n\nT = %d", simulation_i);
		
		
		//Group check
		int new_patient_grp_count;
		int vet_patient_grp_count;
		
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if(currentPatient->waiting && currentPatient->group_b && currentPatient->has_been == 0){
				++new_patient_grp_count;
			}
			if (currentPatient->waiting && currentPatient->group_b && currentPatient->has_been == 1 && currentPatient->till_next_time < 0 && currentPatient->session_num > 0) {
				++vet_patient_grp_count;
			}	
		}
		
		//Group new assign
		if (new_patient_grp_count >= group_size_new) {
			if (isEmptySPsy(&stackPsy) || checkForAvailableGrpPsy(&stackPsy)) {
					Psychiatrist new_Psychiatrist;
					new_Psychiatrist.number = ++number_of_psychiatrists;
					new_Psychiatrist.group_b = 1;
					new_Psychiatrist.waiting = 1;
					for(int i = 0; i < MAX_SIZE_GROUP; ++i)
						new_Psychiatrist.patients_num[i] = 0;
					pushPsy(&stackPsy, new_Psychiatrist); 
				}
				
				for (int j = 0; j <= stackPsy.top; ++j) {
					Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[j];
					if (current_Psychiatrist->waiting && current_Psychiatrist->group_b == 1) {
						for (int z = 0, group_pat_count = 0; z <= stackPat.top && group_pat_count < group_size_new; ++z) {
							Patient *currentPatient = &stackPat.patients[z];
							if (currentPatient->waiting && currentPatient->group_b && currentPatient->has_been == 0) {
								current_Psychiatrist->patients_num[group_pat_count] = currentPatient->number;
								currentPatient->psychiatrist_num = current_Psychiatrist->number;
								currentPatient->waiting = 0;
								currentPatient->out = 0;
								++group_pat_count;
							}
						}
						current_Psychiatrist->waiting = 0;							
						goto further;
					}
				}
				further:
		}
		new_patient_grp_count = 0;
		vet_patient_grp_count = 0;
		
		
		// Check if Group session is over and dissign Psy and Pat
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if (currentPatient->group_b == 1 && currentPatient->time_left < 0) {
				currentPatient->has_been = 1;
				currentPatient->session_num = currentPatient->session_num - 1;
				currentPatient->till_next_time = till_next_time_time;
				int temp_psy_num = currentPatient->psychiatrist_num;
				//currentPatient->psychiatrist_num = 0;
				currentPatient->time_left = group_therapy_ses_len;
				
				for (int j = 0; j <= stackPsy.top; ++j) {
					Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[j];		
					if (temp_psy_num == current_Psychiatrist->number) {
						for (int z = 0; z < MAX_SIZE_GROUP; ++z) {
							if (current_Psychiatrist->patients_num[z] == currentPatient->number) {
							// Shift elements to the left to remove the patient
								for (int d = z; d < MAX_SIZE_GROUP - 1; ++d) {
									current_Psychiatrist->patients_num[d] = current_Psychiatrist->patients_num[d + 1];
								}
								current_Psychiatrist->patients_num[MAX_SIZE_GROUP - 1] = 0; // Clear the last element
								// No need for goto, just break out of the loop
							  break;
							}
						}
					}
				}
			}
		}
		
		for (int j = 0; j <= stackPsy.top; ++j) {
			Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[j];
			if (current_Psychiatrist->group_b == 1 && current_Psychiatrist->patients_num[0] == 0) {
				current_Psychiatrist->waiting = 1;
			}
		}
		
		int Waiting_for_group = 0;
		printf("\n   Pacientai, laukiantys, kol susidarys grupe:");
		
		if (simulation_i == 0){
			printf("\n\tTuscia.");
		} else {
			for (int i = 0; i <= stackPat.top; i++) {
				Patient currentPatient = stackPat.patients[i];
				if(currentPatient.group_b && currentPatient.waiting){
					printf("\n\tPac_%d_grp", currentPatient.number);
					++Waiting_for_group;
				}
			}
				if (Waiting_for_group == 0){
					printf("\n\tTuscia.");
				}
		}
		Waiting_for_group = 0;
		
		
		
		
		int isEmpty = 1;
		// Individual check for Psy and assign
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			
			if (currentPatient->group_b == 0 && currentPatient->waiting == 1) {
				if (isEmptySPsy(&stackPsy) || checkForAvailableIndPsy(&stackPsy)) {
					Psychiatrist new_Psychiatrist;
					new_Psychiatrist.number = ++number_of_psychiatrists;
					new_Psychiatrist.group_b = 0;
					new_Psychiatrist.waiting = 1;
					new_Psychiatrist.patients_num[0] = 0;
					pushPsy(&stackPsy, new_Psychiatrist); 
				}
				
				for (int j = 0; j <= stackPsy.top; ++j) {
					Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[j];
					if (current_Psychiatrist->waiting && current_Psychiatrist->group_b == 0 && currentPatient->group_b == 0 && currentPatient->waiting) {
						currentPatient->psychiatrist_num = current_Psychiatrist->number;
						current_Psychiatrist->patients_num[0] = currentPatient->number;
						currentPatient->waiting = 0;
						currentPatient->out = 0;
						current_Psychiatrist->waiting = 0;
						
						goto out;
					}
				}
				out:
			}
		}

		// Check if Ind session is over and dissign Psy and Pat
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if (currentPatient->group_b == 0 && currentPatient->time_left < 0) {
				currentPatient->has_been = 1;
				currentPatient->session_num = currentPatient->session_num - 1;
				currentPatient->till_next_time = till_next_time_time;
				int temp_psy_num = currentPatient->psychiatrist_num;
				currentPatient->psychiatrist_num = 0;
				currentPatient->time_left = indiv_therapy_ses_len;
				
				for (int j = 0; j <= stackPsy.top; ++j) {
					Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[j];
					if(temp_psy_num == current_Psychiatrist->number){
						current_Psychiatrist->patients_num[0] = 0;
						current_Psychiatrist->waiting = 1;
					}
				}
			}
		}
		
		
		printf("\n\n   Pacientai, kurie yra aptarnaujami:");
		
		//individ
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if (currentPatient->group_b == 0 && currentPatient->waiting == 0 && currentPatient->till_next_time < 0) {
				printf("\n\tPac_%d_ind individualioje terapijoje pas Psi_%d_ind. Likes laikas: %d.", currentPatient->number, currentPatient->psychiatrist_num, currentPatient->time_left);
				currentPatient->time_left = currentPatient->time_left - 1;
				isEmpty = 0;
			}
		}
		
		//Grup
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if (currentPatient->group_b == 1 && currentPatient->waiting == 0 && currentPatient->till_next_time < 0) {
				printf("\n\tPac_%d_grp grupineje terapijoje pas Psi_%d_grp. Likes laikas: %d.", currentPatient->number, currentPatient->psychiatrist_num, currentPatient->time_left);
				
				if (currentPatient->session_num > 0 && coinFlip(unexpected_healing_chance)){
					
					int new_session_num = unexpected_healing_session * group_session_num / 100;
					if (currentPatient->session_num > new_session_num){
						printf(" Issimtis.");
						currentPatient->session_num = new_session_num;
					}
					
				} 
				currentPatient->time_left = currentPatient->time_left - 1;
				isEmpty = 0;
			}
		}
		
		if (isEmpty) {
			printf("\n\tTuscia.");
		}
		isEmpty = 1;
		
		
		printf("\n\n   Psichiatrai, laukiantys klientu:");
		for (int i = 0; i <= stackPsy.top; i++) {
			Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[i];
			if (current_Psychiatrist->waiting == 1) {
				isEmpty = 0;
				printf("\n\tPsi_%d_", current_Psychiatrist->number);
				if (current_Psychiatrist->group_b == 0) {
					printf("ind laukia paciento individualiai terapijai.");
					printf("ind laukia paciento individualiai terapijai.");
				} else {
					printf("grp laukia, kol susirinks grupe.");
				}
			}
		}
		if (isEmpty) {
			printf("\n\tTuscia.");
		}
		
		isEmpty = 1;
		printf("\n\n   Psichiatrai, dirbantys su klientais:");
		for (int i = 0; i <= stackPsy.top; i++) {
			Psychiatrist *current_Psychiatrist = &stackPsy.psychiatrists[i];
			if (current_Psychiatrist->waiting == 0){
				isEmpty = 0;
				printf("\n\tPsi_%d_", current_Psychiatrist->number);
				if (current_Psychiatrist->group_b == 0) {
					printf("ind dirba individualiai su Pac_%d_ind.", current_Psychiatrist->patients_num[0]);
				} else {
					printf("grp dirba su grupe: ");
					for (int j = 0; j < MAX_SIZE_GROUP; ++j) {
						printf("\n\t   Pac_%d_grp", current_Psychiatrist->patients_num[j]);
						if (j < MAX_SIZE_GROUP-1)
							printf(";");
						else 
							printf(".");
					}
				
				}
			}
		}
		
		if (isEmpty) {
			printf("\n\tTuscia.");
		}
		
		printf("\n");
		
		
		for (int i = 0; i <= stackPat.top; i++) {
			Patient *currentPatient = &stackPat.patients[i];
			if (currentPatient->till_next_time > -1 ) {
				currentPatient->till_next_time = currentPatient->till_next_time - 1;
			}
			
			if (currentPatient->till_next_time <= -1 && currentPatient->session_num > 0 && currentPatient->out == 1) {
				currentPatient->waiting = 1;
				currentPatient->out = 1;
				printf("\n   Atejo buves klientas Pac_%d_", currentPatient->number);
				if (currentPatient->group_b)
					printf("grp.");
				else
					printf("ind.");
				
			}
			
		}
		
		if (simulation_i == 0){
			create_new_patient = coinFlip(100);
		} else
			create_new_patient = coinFlip(new_pacient_chance);
		
	
		if(create_new_patient != 0){
			Patient new_p;
			new_p.number = ++number_of_patients;
			if (coinFlip(new_p_choosing_group_t_chance)) {
				new_p.group_b = 1;
				new_p.time_left = group_therapy_ses_len;
				new_p.session_num = group_session_num;
			} else {
				new_p.group_b = 0;
				new_p.time_left = indiv_therapy_ses_len;
				new_p.session_num = indiv_session_num;
			}
			new_p.waiting = 1;
			new_p.out = 1;
			new_p.has_been = 0;
			new_p.till_next_time = till_next_time_time;
			new_p.psychiatrist_num = 0;
			pushPat(&stackPat, new_p); 
			
			
			printf("\n   Atejo naujas klientas Pac_", new_p.number);
			
			if (new_p.group_b) {
				printf("%d_grp, kuris nori lankytis grupinese terapijose.", new_p.number);
			} else {
				printf("%d_ind, kuris nori lankytis pas psichologa individualiai.", new_p.number);
			}
		} else {
			printf("\n   Naujas klientas neatejo.");
		}
		
		
	}
	printf("\n\nSimuliacija baigesi.");
	printf("\n\n\nTRECIA DALIS. Rezultatai.\n");
	
	//printStackPat(&stackPat);

	

	return 0;
}