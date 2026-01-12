#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE_GROUP 5

int patient_count = 0;
int ind_patient_count = 0;
int grp_patient_count = 0;
int psychologist_count = 0;
int ind_psychologist_count = 0;
int grp_psychologist_count = 0;
int money_got_institution = 0;
int temp_money = 0;


typedef struct Patient{
	int number;
	int time_left;
	int group_boolean;
	int has_been;
	int time_till_next;
	int psychologist_num;
	int session_times;
	int money_spent;
	//int hour_count;
}Patient;

typedef struct Psychologist{
	int number;
	int group_boolean;
	int money_got;
	//int hour_count;
	int patients_num[MAX_SIZE_GROUP];
}Psychologist;

typedef struct NodePatient {
    Patient data;
    struct NodePatient* prev;
    struct NodePatient* next;
} NodePatient;

typedef struct QueuePatient {
    NodePatient* front;
    NodePatient* rear;
    int size;
} QueuePatient;


void enqueuePatient(QueuePatient *queue, Patient patient) {
    NodePatient* newNode = (NodePatient*)malloc(sizeof(NodePatient));
    newNode->data = patient;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        newNode->prev = queue->rear;
        queue->rear = newNode;
    }
    queue->size++;
}

Patient dequeuePatient(QueuePatient *queue) {
    if (queue->front == NULL) {
        printf("\n\n-----------------------------------------------------------Queue is empty----------------------------------------\n\n");
        // Returning an empty patient in case of an error
        Patient empty_patient = {0};
        return empty_patient;
    }

    NodePatient* temp = queue->front;
    Patient patient = temp->data;
    if (queue->front == queue->rear) {
        queue->front = NULL;
        queue->rear = NULL;
    } else {
        queue->front = queue->front->next;
        queue->front->prev = NULL;
    }
    free(temp);
    queue->size--;
    return patient;
}


typedef struct NodePsychologist {
    Psychologist data;
    struct NodePsychologist* prev;
    struct NodePsychologist* next;
} NodePsychologist;

typedef struct QueuePsychologist {
    NodePsychologist* front;
    NodePsychologist* rear;
    int size;
} QueuePsychologist;



void enqueuePsychologist(QueuePsychologist *queue, Psychologist psychologist) {
    NodePsychologist* newNode = (NodePsychologist*)malloc(sizeof(NodePsychologist));
    newNode->data = psychologist;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        newNode->prev = queue->rear;
        queue->rear = newNode;
    }
    queue->size++;
}

Psychologist dequeuePsychologist(QueuePsychologist *queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        // Returning an empty psychologist in case of an error
        Psychologist empty_psychologist = {0};
        return empty_psychologist;
    }

    NodePsychologist* temp = queue->front;
    Psychologist psychologist = temp->data;
    if (queue->front == queue->rear) {
        queue->front = NULL;
        queue->rear = NULL;
    } else {
        queue->front = queue->front->next;
        queue->front->prev = NULL;
    }
    free(temp);
    queue->size--;
    return psychologist;
}


int checkForChance (int chance) {
	int rez = rand() % 100;
	if (rez < chance)
		return 1;
	else 
		return 0;
}

void printPatientQueueIncH(QueuePatient *queue) {
    if (queue->front == NULL) {
        printf(" tuscia.");
        return;
    }
    NodePatient *current = queue->front;
	printf("\n\t   ");
	
	printf("{ ");
    while (current != NULL) {
		if (current->data.group_boolean) {
			printf("G");
			printf("%d", current->data.number);
			if (current->data.has_been && (current->data.session_times) > 0) {
				printf("(p=%d)", current->data.session_times);
			}
		} else {
			printf("I");
			printf("%d", current->data.number);
		}
        current = current->next;
		printf(" ");
    }
	printf("}");
}


void printPsychologistQueueIncH(QueuePsychologist *queue) {
    if (queue->front == NULL) {
        printf(" tuscia.");
        return;
    }
    NodePsychologist *current = queue->front;
	printf("\n\t   ");
	printf("{ ");
    while (current != NULL) {
		if (current->data.group_boolean) {
			printf("S");
		} else {
			printf("P");
		}
		printf("%d", current->data.number);
        current = current->next;
		printf(" ");
    }
	printf("}");
}

int printPatientWorkingQueueIncHDecTL(QueuePatient *queue, int ind_therapy_cost, int group_therapy_cost, int indiv_therapy_ses_len, int group_therapy_ses_len) {
	if (queue->front == NULL) {
        return 1;
    }
    NodePatient *current = queue->front;
    while (current != NULL) {
        printf("\n\t   Klientas ");
		
		if (current->data.group_boolean) {
			printf("G");
			printf("%d", current->data.number);
			
			if (current->data.has_been) {
				if (current->data.time_left == 0) {
					printf("(p=%d)", current->data.session_times-1);
				} else 
					printf("(p=%d)", current->data.session_times);
			}
			
		printf(" pas psichologa S%d %d-aja valanda is %d val.", current->data.psychologist_num, (group_therapy_ses_len - current->data.time_left), group_therapy_ses_len);
			if (current->data.time_left == 0)
				printf(" -%d Eur", group_therapy_cost);
		} else {
			printf("I");
			printf("%d", current->data.number);
			//CIA
			//printf("%d", current->data.hour_count);
			printf(" pas psichologa P%d %d-aja valanda is %d val.", current->data.psychologist_num, (indiv_therapy_ses_len - current->data.time_left), indiv_therapy_ses_len);
			if (current->data.time_left == 0)
				printf(" -%d Eur", ind_therapy_cost);
		}
		current->data.time_left = current->data.time_left - 1;
		//current->data.hour_count = current->data.hour_count + 1;
        current = current->next;
    }
	return 0;
}

int printPsychologistWorking(QueuePsychologist *queue, QueuePatient *queuePatient, int ind_therapy_cost, int group_therapy_cost, int group_size_new, int group_size_old, int indiv_therapy_ses_len, int group_therapy_ses_len){
    if (queue->front == NULL) {
        return 1;
    }
    NodePsychologist *current = queue->front;
    while (current != NULL) {		
		if (current->data.group_boolean) {		
			printf("\n\t   Psichologas S%d", current->data.number);
			int temp = current->data.patients_num[0];
			NodePatient *currentPatient = queuePatient->front;
			while (currentPatient->data.number != temp) {
				currentPatient = currentPatient->next;
			}
			
			if(currentPatient->data.has_been){
			printf(" aptarnauja pakartotinius klientus: ");
				for(int i = 0; i < group_size_old; ++i){
					printf("G%d", current->data.patients_num[i]);
	
					if (i < group_size_old-1)
						printf(", ");
					//else
					//	printf(".");
				}
			} else {
			printf(" aptarnauja naujus klientus: ");
				for(int i = 0; i < group_size_new; ++i){
					printf("G%d", current->data.patients_num[i]);
					
					if (i < group_size_new-1)
						printf(", ");
					//else
					//	printf(".");
				}
			}

			printf(". %d-aja valanda is %d val.", (group_therapy_ses_len - currentPatient->data.time_left - 1), group_therapy_ses_len);
			if (currentPatient->data.time_left < 0){ 
				int total;
				if (currentPatient->data.has_been == 1) 
					total = group_therapy_cost * group_size_old;
				else 
					total = group_therapy_cost * group_size_new;
				printf(" +%d Eur", total);
				
			}
			
		} else {
			printf("\n\t   Psichologas ", current->data.number);
			printf("P%d", current->data.number);
			int temp = current->data.patients_num[0];
			NodePatient *currentPatient = queuePatient->front;
			while (currentPatient->data.number != temp) {
				currentPatient = currentPatient->next;
			}

			printf(" aptarnauja klienta I%d", currentPatient->data.number);	
			
			printf(" %d-aja valanda is %d val.", (indiv_therapy_ses_len - currentPatient->data.time_left - 1), indiv_therapy_ses_len);
			
			
			if (currentPatient->data.time_left < 0)
				printf(" +%d Eur", ind_therapy_cost);
		}
		//current->data.hour_count = current->data.hour_count + 1;
        current = current->next;
    }	
	return 0;
}

void initializePatientQueue(QueuePatient **queue){
    *queue = (QueuePatient*)malloc(sizeof(QueuePatient));
    if (*queue == NULL){
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    (*queue)->front = NULL;
    (*queue)->rear = NULL;
    (*queue)->size = 0;
}

void initializePsychologistQueue(QueuePsychologist **queue){
    *queue = (QueuePsychologist*)malloc(sizeof(QueuePsychologist));
    if (*queue == NULL){
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    (*queue)->front = NULL;
    (*queue)->rear = NULL;
    (*queue)->size = 0;
}

void checkPatientWorkingInd(QueuePatient *queue, int till_next_time_time, QueuePatient *queueOut, QueuePatient *queueDone, QueuePsychologist *queuePsyWorking, QueuePsychologist *queuePsyWaiting, int ind_therapy_cost){
	NodePatient *current = queue->front;
	
	//Indiv
	while (current != NULL && current->data.time_left < 0) {
		current->data.has_been = 1;
		current->data.time_till_next = till_next_time_time;
		current->data.psychologist_num = 0;
		current->data.session_times = current->data.session_times - 1;

		current->data.money_spent = current->data.money_spent + ind_therapy_cost;
		money_got_institution += ind_therapy_cost;
		temp_money += ind_therapy_cost;
		
		Patient patient = dequeuePatient(queue);
		
		if (current->data.session_times == 0)		
			enqueuePatient(queueDone, patient);
		else 
			enqueuePatient(queueOut, patient);
		
		Psychologist psychologist = dequeuePsychologist(queuePsyWorking);
		psychologist.patients_num[0] = 0;
		
		psychologist.money_got = psychologist.money_got + ind_therapy_cost;
		enqueuePsychologist(queuePsyWaiting, psychologist);
			
        current = current->next;
    }
}

void checkPatientWorkingGrp(QueuePatient *queue_pat_grp_working, int till_next_time_time, QueuePatient *queue_pat_out, QueuePatient *queue_pat_done, QueuePsychologist *queue_psy_g_working, QueuePsychologist *queue_psy_g_waiting, int group_therapy_cost, int group_size_new, int group_size_old){
	NodePatient *current = queue_pat_grp_working->front;
	int upper = 0;
	int total = 0;
	while (current != NULL && current->data.time_left < 0) {
		if (current->data.has_been){
			upper = group_size_old;
			total = group_size_old * group_therapy_cost;
			
		} else {
			upper = group_size_new;
			total = group_size_new * group_therapy_cost;
		}
		
		for(int i = 0; i < upper; ++i) {
			if (i < upper-1)	
				current = current->next;	
			
			Patient patient = dequeuePatient(queue_pat_grp_working);
			//printf("\nP = %d;", patient.number);
			patient.has_been = 1;
			patient.time_till_next = till_next_time_time;
			patient.psychologist_num = 0;
			patient.session_times = patient.session_times - 1;
			patient.money_spent = patient.money_spent + group_therapy_cost;
			money_got_institution += group_therapy_cost;
			temp_money += group_therapy_cost;
			
			if (patient.session_times <= 0)		
				enqueuePatient(queue_pat_done, patient);
			else
				enqueuePatient(queue_pat_out, patient);
						
		}
		
			Psychologist psychologist = dequeuePsychologist(queue_psy_g_working);
			//printf("\nGAY");
			for (int i = 0; i < upper; ++i)
				psychologist.patients_num[i] = 0;
			
			psychologist.money_got = psychologist.money_got + total;
			enqueuePsychologist(queue_psy_g_waiting, psychologist);
		upper = 0;
		
        current = current->next;
		
    }
}


void PatientOutDecTTN (QueuePatient *queue) {
	NodePatient *current = queue->front;
    while (current != NULL) {
        current->data.time_till_next = current->data.time_till_next - 1;		
        current = current->next;
    }
}

int countHasBeenAndNotGrpPat (QueuePatient *queue, int *hasBeenCount, int *notHasBeenCount) {
	NodePatient *current = queue->front;
    while (current != NULL) {
		if (current->data.has_been)
        	(*hasBeenCount) = (*hasBeenCount) + 1;
		else
			(*notHasBeenCount) = (*notHasBeenCount) + 1;
		current = current->next;
    }
}

void decAndEnqPatientGrp(QueuePatient *queue, QueuePatient *queueWorkingPat, QueuePsychologist *queueWaitingPsy, QueuePsychologist *queueWorkingPsy, int group_size, int *group_psy_count, int group_psy_max, int hbSF) {
    NodePatient *current = queue->front;
    int count = 0;
	Patient patient;
	Psychologist psychologist;
	
	if ((*group_psy_count) < group_psy_max && queueWaitingPsy->front == NULL) {	
		psychologist.group_boolean = 1;
		//psychologist.hour_count = 0;
		psychologist.money_got = 0;
		psychologist.number = ++grp_psychologist_count;
		++psychologist_count;
		++(*group_psy_count);
	} else if (queueWaitingPsy->front != NULL) {
		psychologist = dequeuePsychologist(queueWaitingPsy);
	} else {
		return;
	}

    while (current != NULL && count < group_size) {
	
	//printf("\nNr. %d, ", current->data.number);
		if (current->data.has_been == hbSF) {
			patient = current->data;
		
			// If the patient is at the front of the queue
			if (current == queue->front) {
				Patient patient = dequeuePatient(queue);
				//printf("Front: %d, ", current->data.number);
				current = queue->front;
				
				psychologist.patients_num[count] = patient.number;
				patient.psychologist_num = psychologist.number;
				enqueuePatient(queueWorkingPat, patient);
				++count;	
				goto end;
				
			} else if (current == queue->rear) {
				NodePatient *temp = current->prev;
				temp->next = NULL;
				queue->rear = temp;
				queue->size--;
				//printf("Rear: %d, ", current->data.number);
			} else {
				// If the patient is in the middle of the queue
				//printf("Middle: %d, ", current->data.number);
				NodePatient *prevNode = current->prev;
				NodePatient *nextNode = current->next;
				prevNode->next = nextNode;
				nextNode->prev = prevNode;
				queue->size--;
			}
			
			psychologist.patients_num[count] = patient.number;
			patient.psychologist_num = psychologist.number;
			enqueuePatient(queueWorkingPat, patient);
			++count;	
		}
		//printf("\nCurrent. %d, ", current);
        current = current->next;
		//printf("\nCurrent->next. %d, ", current);
		end:
    }
	enqueuePsychologist(queueWorkingPsy, psychologist);
}


Patient findAndDeq(QueuePatient *queue, int number) {
    NodePatient *current = queue->front;
	while( current->data.number != number && current != NULL){
		current = current->next;
	}
	//printf("\nNr. %d, ", current->data.number);

	Patient patient = current->data;
	// If the patient is at the front of the queue
	if (current == queue->front) {
		patient = dequeuePatient(queue);
		
	} else if (current == queue->rear) {
		NodePatient *temp = current->prev;
		temp->next = NULL;
		queue->rear = temp;
		queue->size--;
		//printf("Rear: %d, ", current->data.number);
	} else {
		// If the patient is in the middle of the queue
		//printf("Middle: %d, ", current->data.number);
		NodePatient *prevNode = current->prev;
		NodePatient *nextNode = current->next;
		prevNode->next = nextNode;
		nextNode->prev = prevNode;
		queue->size--;
	}	
	return patient;
}

int countPatients(QueuePatient *queue) {
    int count = 0;
    NodePatient *current = queue->front;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int countPsychologists(QueuePsychologist *queue) {
    int count = 0;
    NodePsychologist *current = queue->front;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}


void countMoneyPsy(QueuePsychologist *queue, int *moneyIND, int *moneyGRP){
	NodePsychologist *current = queue->front;	
    while (current != NULL) {
		if (current->data.group_boolean)
			(*moneyGRP) += current->data.money_got;
		else
			(*moneyIND) += current->data.money_got;
        current = current->next;
	}
}

void countMoneyPat(QueuePatient *queue, int *moneyIND, int *moneyGRP){
	NodePatient *current = queue->front;
    while (current != NULL) {
		if (current->data.group_boolean)
			(*moneyGRP) += current->data.money_spent;
		else
			(*moneyIND) += current->data.money_spent;
        current = current->next;
	}
}

void printClientEnd(int num){
	int last_digit = num%10;
	if (last_digit == 0) {
		printf("klientu");
	} else if (last_digit == 1){
		printf("klientas");
	} else {
		printf("klientai");
	}
}

int main(){
	FILE *out_f_ptr;
	
	//char *out_file_name = "3uzd-10var-protokolas_1-Klimasevski-20240516.txt";
	//char *out_file_name = "3uzd-10var-protokolas_2-Klimasevski-20240516.txt";
	//char *out_file_name = "3uzd-10var-protokolas_3-Klimasevski-20240516.txt";
	//char *out_file_name = "3uzd-10var-protokolas_4-Klimasevski-20240516.txt";
	char *out_file_name = "3uzd-10var-protokolas_5-Klimasevski-20240516.txt";
	
	out_f_ptr = freopen(out_file_name, "w+", stdout);
	
	int group_size_new = 5; // K
	int group_size_old = 3; // K
	
	int indiv_psy_max = 3; //N
	int group_psy_max = 2; //N

	
	int group_therapy_ses_len = 5; // GrT
	int indiv_therapy_ses_len = 2; // InT
	
	int unexpected_healing_chance = 50; // P2
	int unexpected_healing_session = 50; // H
	
	//int new_patient_chance = 70; // P1
	int new_patient_chance = 100; // P1
	
	//int new_p_choosing_indiv_t_chance = 20; // P3
	//int new_p_choosing_indiv_t_chance = 50; // P3
	//int new_p_choosing_indiv_t_chance = 80; // P3
	//int new_p_choosing_indiv_t_chance = 100; // P3
	int new_p_choosing_indiv_t_chance = 0; // P3
	
	int till_next_time_time = 2; // D2
	int ind_therapy_cost = 20; // InK
	int group_therapy_cost = 10; // GrK
	
	int simulation_len = 100; // T
	

	int waiting_ind_count = 0;
	int waiting_grp_HB_count = 0;
	int waiting_grp_count = 0;
	
	int waiting_ind_total = 0;
	int waiting_grp_HB_total = 0;
	int waiting_grp_total = 0;
	
	

	int indiv_session_times = 2;
	int group_session_times = 3;
	
	srand(time(NULL));  
	
	int indiv_psy_count = 0;
	int group_psy_count = 0;
	
	int rspNum = 0;
	
	NodePatient *randomly_selected_pat_node;

	
	QueuePatient *queue_pat_ind_waiting;
	initializePatientQueue(&queue_pat_ind_waiting);
	
	QueuePatient *queue_pat_grp_waiting;
	initializePatientQueue(&queue_pat_grp_waiting);
	
	QueuePatient *queue_pat_ind_working;
	initializePatientQueue(&queue_pat_ind_working);
	
	QueuePatient *queue_pat_grp_working;
	initializePatientQueue(&queue_pat_grp_working);
	
	QueuePatient *queue_pat_grp_HB_working;
	initializePatientQueue(&queue_pat_grp_HB_working);
	
	QueuePatient *queue_pat_out;
	initializePatientQueue(&queue_pat_out);
	
	QueuePatient *queue_pat_done;
	initializePatientQueue(&queue_pat_done);
	
	
	QueuePsychologist *queue_psy_g_waiting;
	initializePsychologistQueue(&queue_psy_g_waiting);
		
	QueuePsychologist *queue_psy_i_waiting;
	initializePsychologistQueue(&queue_psy_i_waiting);
	
	QueuePsychologist *queue_psy_g_working;
	initializePsychologistQueue(&queue_psy_g_working);
	
	QueuePsychologist *queue_psy_g_HB_working;
	initializePsychologistQueue(&queue_psy_g_HB_working);
	
	QueuePsychologist *queue_psy_i_working;
	initializePsychologistQueue(&queue_psy_i_working);
	
	
	printf("3 uzduotis. 10 variantas. A. Klimasevski. 1 kursas. 5 grupe. 1 pogrupis.");
	
	printf("\n\nSalyga. ");
	printf("Apsilankymas pas psichologą (ADT: eile, ilgas sveikas skaicius). \nKonsultacijas teikia keli psichologai. Dalis ju (N) formuoja grupes is K zmoniu (grupines terapijos trukme GrT valandu). \nKiti (M) priima pacientus individualiai terapijai (trukmė InT valandu). Kiekvienas naujai atėjes pacientas \n(naujo paciento pasirodymo tikimybė P1, pakartotinai pacientai ateina po tam tikro laiko D) gali pasirinkti individualia \nterapija (su tikimybe P3) ar grupine terapija (su tikimybe 1 minus P3). Kol susirenka grupe grupinei terapijai, \ni ja pretenduojantys pacientai turi laukti. Pakartotinai ateje pacientai pas savo psichologa gali rinktis \nir mazesnemis grupemis, taciau negali eiti kartu su naujokais. Individualus pacientai sveiksta greiciau nei grupiniai \n(jiems butina maziau terapiju). Taciau pasitaiko isimciu, kai grupiniai pacientai (tikimybe P2) pasveiksta \nper H procentu butinu grupiniu terapiju. Individuli terapija kainuoja InK euru, grupine GrK euru.\n\nKoki terapijos metoda turetu pasirinkti pacientas, optimizuodamas savo isteklius, bei kiek ir kokiu psichologu \nturetu samdyti istaiga?\n\nSimuliavimo trukme 100 val.\nTestas1. Individualiu psichologu 3, grupiniu 2. Individualios terapijos trukme InT=2 val., grupines GrT=5 val. \nPacientu skaicius grupeje: nauju K=5 pacientai arba pakartotinu K=3 pacientai. Tikimybe ateiti naujam pacientui \nP1=70 %%. Tikimybe grupiniam pacientui pasveikti greiciau P2=50 %% ir H=50 %%. Tikimybe naujam pacientui pasirinkti \nindividualia terapija P3=20 %%. Pakartotinai pacientas ateiti gali po D=2 val. Pasveikti butina individualiu \nterapiju: 2, grupiniu: 3. Individualios terapijos kaina InK=20 Eur, grupines GrK=10 Eur.\nTestas2. Kaip Teste1, bet P3=50 %%.\nTestas3. Kaip Teste1, bet P3=80 %%.");
	
	printf("\nStudento sukurti testai:");
	printf("\nTestas4. Tik individualus klientai. Kaip Teste 1, bet P1=100 %%, P3=100 %%.");
	printf("\nTestas5. Tik grupiniai klientai. Kaip Teste 1, bet P1=100 %%, P3=0 %%.");
	int number = 0;
	
	printf("\n\nProtokole bus naudojami trumpiniai:", ++number);
	printf("\n%3d) Individualus klientas:\t\t   I", ++number);
	printf("\n%3d) Grupinis klientas:\t\t\t   G", ++number);
	printf("\n%3d) Pakartotinis grupinis klientas:\t   G(p=(terapiju likutis))", ++number);
	printf("\n%3d) Individualus psichologas:\t\t   P", ++number);
	printf("\n%3d) Grupinis psichologas:\t\t   S", ++number);
	
	number = 0;
	
	printf("\n\n\nPIRMOJI DALIS. Pradiniai duomenys");
	
	printf("\n%3d) Simuliavimo trukme:\t\t\t\t\t\t%3d valandu", ++number, simulation_len);
	printf("\n%3d) Individualiu psichologu skaicius:\t\t\t\t\t%3d individualus psichologai", ++number, indiv_psy_max);
	printf("\n%3d) Grupiniu psichologu skaicius:\t\t\t\t\t%3d grupiniai psichologai", ++number, group_psy_max);
	printf("\n%3d) Indvidualios terapijos trukme:\t\t\t\t\t%3d valandos", ++number, indiv_therapy_ses_len);
	printf("\n%3d) Grupines terapijos trukme:\t\t\t\t\t\t%3d valandos", ++number, group_therapy_ses_len);
	printf("\n%3d) Klientu skaicius naujoku grupeje:\t\t\t\t\t%3d klientai", ++number, group_size_new);
	printf("\n%3d) Klientu skaicius pakartotiniu grupeje:\t\t\t\t%3d klientai", ++number, group_size_old);
	printf("\n%3d) Tikimybe ateiti naujam klientui:\t\t\t\t\t%3d %%", ++number, new_patient_chance);
	printf("\n%3d) Tikimybe grupiniam klientui pasveikti greiciau:\t\t\t%3d %%", ++number, unexpected_healing_chance);
	printf("\n%3d) Pasveikimo greiciau procentas butinu grupiniu terapiju:\t\t%3d %%", ++number, unexpected_healing_session);
	printf("\n%3d) Tikimybe naujam klientui pasirinkti individualia terapija:\t\t%3d %%", ++number, new_p_choosing_indiv_t_chance);
	printf("\n%3d) Po kiek laiko gali pakartotinai ateiti klientas:\t\t\t%3d valandu", ++number, till_next_time_time);
	printf("\n%3d) Pasveikti butina individualiu terapiju:\t\t\t\t%3d terapiju", ++number, indiv_session_times);
	printf("\n%3d) Pasveikti butina grupiniu terapiju:\t\t\t%\t%3d terapiju", ++number, group_session_times);
	printf("\n%3d) Individualios terapijos kaina:\t\t\t\t\t%3d Eur", ++number, ind_therapy_cost);
	printf("\n%3d) Grupines terapijos kaina:\t\t\t\t\t\t%3d Eur", ++number, group_therapy_cost);
	
	int new_ses_num = 0;

	printf("\n\n\nANTROJI DALIS. Vykdymo zingsniai\n\n");
	
	for (int simulation_i = 0; simulation_i <= simulation_len; ++simulation_i) {
		
		int new_patient_boolean = 0;
		int new_patient_grp_boolean = 0;
		int old_patient_boolean = 0;
		int unexpected_boolean = 0;
		
		printf("T = %d val.", simulation_i);
		
		printf("\n BUSENA_%d", simulation_i);
		
		
		if (checkForChance(new_patient_chance) || simulation_i == 0) {
			new_patient_boolean = 1;
			printf("\n   Naujas klientas ");
			
			if (checkForChance(new_p_choosing_indiv_t_chance)) {
				new_patient_grp_boolean = 1;
				printf("I");
				printf("%d", ind_patient_count+1);
				printf(" prie duru.");
			} else {
				printf("G");
				printf("%d", grp_patient_count+1);
				printf(" prie duru.");
				if(checkForChance(unexpected_healing_chance)) {
					unexpected_boolean = 1;
					new_ses_num = round(((float)group_session_times * unexpected_healing_session)/100);
					printf(" Klientas G%d pasveiks greiciau, per %d terapijas is %d butinu.", grp_patient_count+1, new_ses_num, group_session_times);
				}
			}
			
		} //else
			//printf("\n   Naujas klientas neatejo.");
		
			if (queue_pat_out->front != NULL && queue_pat_out->front->data.time_till_next <= 0) {
				if (checkForChance(new_patient_chance)){
					old_patient_boolean = 1;
					
					//--New--
					NodePatient *randomly_selected_pat_node = queue_pat_out->front;
					int upper = queue_pat_out->size;
					
					int randomly_selected_pat_out_ready = rand() % (upper)+1;
					for(int i = 1; i < randomly_selected_pat_out_ready && randomly_selected_pat_node != NULL; ++i) {
						randomly_selected_pat_node = randomly_selected_pat_node->next;
					}
					//randomly_selected_pat_node = current;
					rspNum = randomly_selected_pat_node->data.number;
					
					printf("\n   Pakartotinis klientas ");
					
					if (randomly_selected_pat_node->data.group_boolean == 1){
						printf("G");
						printf("%d(p=%d)", randomly_selected_pat_node->data.number, randomly_selected_pat_node->data.session_times);
					}else{
						printf("I");
						printf("%d", randomly_selected_pat_node->data.number);
					}
					printf(" prie duru.");
					
				} //else
					//printf("\n   Pakartotinis klientas neatejo.");
			}
		
				
		//CIA	
		if (new_patient_boolean) {
			Patient new_patient;
			//new_patient.number = ++patient_count;
			++patient_count;
			//new_patient.hour_count = 0;
			new_patient.has_been = 0;
			new_patient.money_spent = 0;
			
			if (new_patient_grp_boolean) {
				new_patient.number = ++ind_patient_count;
				new_patient.group_boolean = 0;
				new_patient.time_left = indiv_therapy_ses_len - 1;
				new_patient.session_times = indiv_session_times;
				enqueuePatient(queue_pat_ind_waiting, new_patient);
				
			} else {
				new_patient.number = ++grp_patient_count;
				new_patient.group_boolean = 1;
				new_patient.time_left = group_therapy_ses_len - 1;
				
				if (unexpected_boolean) {
					new_patient.session_times = new_ses_num;
				} else 
					new_patient.session_times = group_session_times;
				enqueuePatient(queue_pat_grp_waiting, new_patient);
			}
		}
		
		//NEW
		if (old_patient_boolean) {
			Patient old_patient = findAndDeq(queue_pat_out, rspNum);
			if (old_patient.group_boolean) {
				old_patient.time_left = group_therapy_ses_len - 1;
				enqueuePatient(queue_pat_grp_waiting, old_patient);
				
			} else {
				old_patient.time_left = indiv_therapy_ses_len - 1;
				enqueuePatient(queue_pat_ind_waiting, old_patient);
			}
		}
			
			
		
		printf("\n   1) Klientai:");
		
			printf("\n\tIndividualios terapijos laukimo eile:");
				printPatientQueueIncH(queue_pat_ind_waiting);
		
			printf("\n\tGrupines terapijos laukimo eile:");
				printPatientQueueIncH(queue_pat_grp_waiting);
		
		printf("\n   2) Psichologai:");
		
			printf("\n\tIndividualios terapijos laukimo eile:");
				printPsychologistQueueIncH(queue_psy_i_waiting);
			
		
			printf("\n\tGrupines terapijos laukimo eile:");
				printPsychologistQueueIncH(queue_psy_g_waiting);
				
				
		if (simulation_i == simulation_len)
			break;		
				
				
		//Priskirimas IND		
		if (queue_pat_ind_waiting->size > 0 && queue_psy_i_waiting->front != NULL) {
			Psychologist oldPsychologist = dequeuePsychologist(queue_psy_i_waiting);
			
			Patient firstPatient = dequeuePatient(queue_pat_ind_waiting);
			oldPsychologist.patients_num[0] = firstPatient.number;
			firstPatient.psychologist_num = oldPsychologist.number;
			
			enqueuePatient(queue_pat_ind_working, firstPatient);
			enqueuePsychologist(queue_psy_i_working, oldPsychologist);
			
		} else if (queue_pat_ind_waiting->size > 0 && indiv_psy_count < indiv_psy_max) {
			Psychologist newPsychologist;
			newPsychologist.group_boolean = 0;
			//newPsychologist.hour_count = 0;
			newPsychologist.money_got = 0;
			newPsychologist.number = ++ind_psychologist_count;
			++psychologist_count;
			++indiv_psy_count;
			
			Patient firstPatient = dequeuePatient(queue_pat_ind_waiting);
			newPsychologist.patients_num[0] = firstPatient.number;
			firstPatient.psychologist_num = newPsychologist.number;
			
			enqueuePatient(queue_pat_ind_working, firstPatient);
			enqueuePsychologist(queue_psy_i_working, newPsychologist);
		} 
		
		//Priskirimas GRP
		if (queue_pat_grp_waiting->size >= group_size_new || queue_pat_grp_waiting->size >= group_size_old) {
			
			int hasBeenCount = 0;
			int notHasBeenCount = 0;
			countHasBeenAndNotGrpPat(queue_pat_grp_waiting, &hasBeenCount, &notHasBeenCount);
			
			//printf("\nHSB: %d\nNHSB: %d\n", hasBeenCount, notHasBeenCount);
			again:
			if (notHasBeenCount >= group_size_new) {
				notHasBeenCount -= group_size_new;
				decAndEnqPatientGrp(queue_pat_grp_waiting, queue_pat_grp_working, queue_psy_g_waiting, queue_psy_g_working, group_size_new, &group_psy_count, group_psy_max, 0);
				goto again;
			}
			if (hasBeenCount >= group_size_old) {
				hasBeenCount -= group_size_old;
				decAndEnqPatientGrp(queue_pat_grp_waiting, queue_pat_grp_HB_working, queue_psy_g_waiting, queue_psy_g_HB_working, group_size_old, &group_psy_count, group_psy_max, 1);
				goto again;
			}	
		}
		
		
		
		NodePatient *tmp = queue_pat_grp_waiting->front;
		while (tmp != NULL) {
			if (tmp->data.has_been)
				++waiting_grp_HB_count;
			else
				++waiting_grp_count;
			tmp = tmp->next;	
		}		
		
		tmp = queue_pat_ind_waiting->front;
		while (tmp != NULL) {
			++waiting_ind_count;
			tmp = tmp->next;	
		}
		//printf("\n\nGRP: %d\n GRP HB: %d\n\n", waiting_grp_HB_count, waiting_grp_count);
		
		waiting_grp_total += waiting_grp_count;
		waiting_grp_HB_total += waiting_grp_HB_count;
		waiting_ind_total += waiting_ind_count;
		
		waiting_grp_HB_count = 0;
		waiting_grp_count = 0;
		waiting_ind_count = 0;
		
		printf("\n\n VEIKSMAI_%d", simulation_i+1);
		
			printf("\n   1) Klientai:");
				printf("\n\tIndividualioje terapijoje:");
					int empty1 = 0;
					int empty2 = 0;
					empty1 = printPatientWorkingQueueIncHDecTL(queue_pat_ind_working, ind_therapy_cost, group_therapy_cost, indiv_therapy_ses_len, group_therapy_ses_len);
					if(empty1)
						printf(" tuscia.");
					empty1 = 0;
					

				printf("\n\tGrupineje terapijoje:");
				
					empty1 = printPatientWorkingQueueIncHDecTL(queue_pat_grp_working, ind_therapy_cost, group_therapy_cost, indiv_therapy_ses_len, group_therapy_ses_len);
					empty2 = printPatientWorkingQueueIncHDecTL(queue_pat_grp_HB_working, ind_therapy_cost, group_therapy_cost, indiv_therapy_ses_len, group_therapy_ses_len);
					if(empty1 && empty2)
						printf(" nesusidare grupe.");
					empty1 = 0;	
					empty2 = 0;
			
			printf("\n   2) Psichologai:");
			
				printf("\n\tIndividualioje terapijoje:");	
					
					empty1 = printPsychologistWorking(queue_psy_i_working, queue_pat_ind_working, ind_therapy_cost, group_therapy_cost, group_size_new, group_size_old, indiv_therapy_ses_len, group_therapy_ses_len);
					
					if(empty1)
						printf(" tuscia.");
					empty1 = 0;

				
				printf("\n\tGrupineje terapijoje:");
					empty1 = printPsychologistWorking(queue_psy_g_working, queue_pat_grp_working, ind_therapy_cost, group_therapy_cost, group_size_new, group_size_old, indiv_therapy_ses_len, group_therapy_ses_len);
					empty2 = printPsychologistWorking(queue_psy_g_HB_working, queue_pat_grp_HB_working, ind_therapy_cost, group_therapy_cost, group_size_new, group_size_old, indiv_therapy_ses_len, group_therapy_ses_len);
					if(empty1 && empty2)
						printf(" nesusidare grupe.");
					empty1 = 0;
					empty2 = 0;

		
		PatientOutDecTTN(queue_pat_out);

		checkPatientWorkingInd(queue_pat_ind_working, till_next_time_time, queue_pat_out, queue_pat_done, queue_psy_i_working, queue_psy_i_waiting, ind_therapy_cost);
		
		checkPatientWorkingGrp(queue_pat_grp_working, till_next_time_time, queue_pat_out, queue_pat_done, queue_psy_g_working, queue_psy_g_waiting, group_therapy_cost, group_size_new, group_size_old);
		
		checkPatientWorkingGrp(queue_pat_grp_HB_working, till_next_time_time, queue_pat_out, queue_pat_done, queue_psy_g_HB_working, queue_psy_g_waiting, group_therapy_cost, group_size_new, group_size_old);
		
		printf("\n\n Busena valandos pabaigoje.", simulation_i);
				 
			printf("\n   Istaiga per einamaja valanda uzdirbo: %d Eur", temp_money);
			
			temp_money = 0;
			
			printf("\n   Istaigos pajamos per %d val. perioda: %d Eur", simulation_i+1,money_got_institution);
				
		
		printf("\n   1) Klientai:");
		
			printf("\n\tIndividualios terapijos laukimo eile:");
				printPatientQueueIncH(queue_pat_ind_waiting);
		
			printf("\n\tGrupines terapijos laukimo eile:");
				printPatientQueueIncH(queue_pat_grp_waiting);
				
		
		printf("\n   2) Psichologai:");
		
			printf("\n\tIndividualios terapijos laukimo eile:");
				printPsychologistQueueIncH(queue_psy_i_waiting);
			
		
			printf("\n\tGrupines terapijos laukimo eile:");
				printPsychologistQueueIncH(queue_psy_g_waiting);
				
		printf("\n   3) Negriztamai aptarnauti klientai:");
			printPatientQueueIncH(queue_pat_done);
		
		
	printf("\n\n\n");	
	
	new_patient_boolean = 0;
	new_patient_grp_boolean = 0;
	old_patient_boolean = 0;
	unexpected_boolean = 0;
	}
	
	printf("\n\n\nTRECIOJI DALIS. Rezultatai\n");
	
	
	int patientWaitingInd = 0;
	int patientWaitingGrp = 0;
	
	int patientWorkingInd = 0;
	int patientWorkingGrp = 0;
	int patientWorkingGrpHB = 0;
	
	int patientOut = 0;
	
	int psychologistWaitingInd = 0;
	int psychologistWaitingGrp = 0;
	
	int psychologistWorkingInd = 0;
	int psychologistWorkingGrp = 0;
	int psychologistWorkingGrpHB = 0;	
	
	patientWaitingInd = countPatients(queue_pat_ind_waiting);
	patientWaitingGrp = countPatients(queue_pat_grp_waiting);
	
	patientWorkingInd = countPatients(queue_pat_ind_working);
	patientWorkingGrp = countPatients(queue_pat_grp_working);
	patientWorkingGrpHB = countPatients(queue_pat_grp_HB_working);
	
	patientOut = countPatients(queue_pat_out);
	
	psychologistWaitingInd = countPsychologists(queue_psy_i_waiting);
	psychologistWaitingGrp = countPsychologists(queue_psy_g_waiting);
	
	psychologistWorkingInd = countPsychologists(queue_psy_i_working);
	psychologistWorkingGrp = countPsychologists(queue_psy_g_working);
	psychologistWorkingGrpHB = countPsychologists(queue_psy_g_HB_working);
	
	int patientDone = 0;
	patientDone = countPatients(queue_pat_done);
	
	
	int countGRPdone = 0;
	int countINDdone = 0;
    NodePatient *current = queue_pat_done->front;
    while (current != NULL) {
		if (current->data.group_boolean)
			++countGRPdone;
		else
			++countINDdone;
        current = current->next;
	}
	
	int countGRPout = 0;
	int countINDout = 0;
    current = queue_pat_out->front;
	
    while (current != NULL) {
		if (current->data.group_boolean)
			++countGRPout;
		else
			++countINDout;
        current = current->next;	
	}
	
	int temp;
	
	temp =  patientWaitingInd+patientWorkingInd+countINDdone+countINDout+patientWaitingGrp+patientWorkingGrp+patientWorkingGrpHB+countGRPdone+countGRPout;
	printf("\nAtejusiu klientu skaicius:\t\t\t\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = patientWaitingInd+patientWorkingInd+countINDdone+countINDout;
	printf("\nIndividualias terapijas lankanciu klientu skaicius:\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = patientWaitingGrp+patientWorkingGrp+patientWorkingGrpHB+countGRPdone+countGRPout;
	printf("\nGrupines terapijas lankanciu klientu skaicius:\t\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);	
	
		
	temp = patientDone;
	printf("\n\nPasveikusiu klientu skaicius:\t\t\t\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = countINDdone;
	printf("\nIndividualiose terapijose pasveikusiu klientu skaicius:\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = countGRPdone;
	printf("\nGrupinese terapijose pasveikusiu klientu skaicius:\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = patientWaitingInd+patientWorkingInd+countINDout+patientWaitingGrp+patientWorkingGrp+patientWorkingGrpHB+countGRPout;
	printf("\n\nDar galutinai nepasveikusiu klientu skaicius:\t\t\t\t\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = patientWaitingInd+patientWorkingInd+countINDout;
	printf("\nIndividualias terapijas lankanciu dar galutinai nepasveikusiu klientu skaicius:\t\t%5d ", temp);
	printClientEnd(temp);
	
	temp = patientWaitingGrp+patientWorkingGrp+patientWorkingGrpHB+countGRPout;
	printf("\nGrupines terapijas lankanciu dar galutinai nepasveikusiu klientu skaicius:\t\t%5d ", temp);
	printClientEnd(temp);
	
	int indPercent = 0;
	int temporary = patientWaitingInd+patientWorkingInd+countINDdone+countINDout;
	if (temporary != 0){
		indPercent = countINDdone*100/temporary;
		printf("\n\nIndividualiu galutinai pasveikusiu klientu procentas is visu individualiu klientu:\t%5d %%", indPercent);
	} else {
		printf("\n\nIndividualiu galutinai pasveikusiu klientu procentas is visu individualiu klientu:\t   dalyba is nulio negalima.");
	}
		
	temporary = patientWaitingGrp+patientWorkingGrp+patientWorkingGrpHB+countGRPdone+countGRPout;
	
	int grpPercent = 0;
	if (temporary != 0){
		grpPercent = countGRPdone*100/temporary;
		printf("\nGrupiniu galutinai pasveikusiu klientu procentas is visu grupiniu klieientu:\t\t%5d %%", grpPercent);
	} else {
		printf("\nGrupiniu galutinai pasveikusiu klientu procentas is visu grupiniu klieientu:\t\t   dalyba is nulio negalima.");
	}
		
	int conclusion_num = 0;
	printf("\n\n%d) ISVADA: ", ++conclusion_num);
	if (indPercent > grpPercent) {
		printf("Isgyjimo atzvilgiu klientas turetu rinktis individualu terapijos metoda.");
	} else if (indPercent < grpPercent) {
		printf("Isgyjimo atzvilgiu klientas turetu rinktis grupini terapijos metoda.");
	} else {
		printf("Isgyjimo atzvilgiu nera skirtumo, kuri terapijos metoda klientas pasirinks.");
	}
	
	int moneyINDpat = 0;
	int moneyGRPpat = 0;
	
	countMoneyPat(queue_pat_ind_waiting, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_grp_waiting, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_ind_working, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_grp_working, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_grp_HB_working, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_out, &moneyINDpat, &moneyGRPpat);
	countMoneyPat(queue_pat_done, &moneyINDpat, &moneyGRPpat);
	
	int patDoneMoney = 0;
	current = queue_pat_done->front;
    while (current != NULL) {
		patDoneMoney += current->data.money_spent;
        current = current->next;	
	}
	
	int moneyINDpatDone = 0;
	int moneyGRPpatDone = 0;

	countMoneyPat(queue_pat_done, &moneyINDpatDone, &moneyGRPpatDone);
	
	printf("\n\nGalutinai pasveikusiu klientu islaidos:\t\t\t\t\t\t\t%5d Eur", patDoneMoney);
	printf("\nIndividualias terapijas lankiusiu ir galutinai pasveikusiu klientu islaidos:\t\t%5d Eur", moneyINDpatDone);
	printf("\nGrupines terapijas lankiusiu ir galutinai pasveikusiu klientu islaidos:\t\t\t%5d Eur", moneyGRPpatDone);
	
	int averageDonePat = patDoneMoney/patientDone;

	
	
	printf("\n\nGalutinai pasveikusiu klientu islaidu vidurkis:\t\t\t\t\t\t%5d Eur", averageDonePat);
	
	int averageDonePatIND = 0;
	if (countINDdone != 0){
		averageDonePatIND = moneyINDpatDone/countINDdone;
		printf("\nIndividualiu galutinai pasveikusiu klientu islaidu vidurkis:\t\t\t\t%5d Eur", averageDonePatIND);
	} else {
		printf("\nIndividualiu galutinai pasveikusiu klientu islaidu vidurkis:\t\t\t\t   dalyba is nulio negalima.");
	}
	
	
	
	
	int averageDonePatGRP = 0;
	if (countGRPdone != 0){
		averageDonePatGRP = moneyGRPpatDone/countGRPdone;
		printf("\nGrupiniu galutinai pasveikusiu klientu islaidu vidurkis:\t\t\t\t%5d Eur", averageDonePatGRP);
	} else {
		printf("\nGrupiniu galutinai pasveikusiu klientu islaidu vidurkis:\t\t\t\t   dalyba is nulio negalima.");
	}
		
	printf("\n\n%d) ISVADA: ", ++conclusion_num);
	if (averageDonePatIND < averageDonePatGRP && averageDonePatIND != 0) {
		printf("Piniginiu sanaudu atzvilgiu klientas turetu rinktis individualu terapijos metoda.");
	} else if (averageDonePatIND == 0){
		printf("Piniginiu sanaudu atzvilgiu klientas turetu rinktis grupini terapijos metoda.");
	}else if (averageDonePatIND > averageDonePatGRP && averageDonePatGRP != 0) {
		printf("Piniginiu sanaudu atzvilgiu klientas turetu rinktis grupini terapijos metoda.");
	} else if(averageDonePatGRP == 0){
		printf("Piniginiu sanaudu atzvilgiu klientas turetu rinktis individualu terapijos metoda.");
	}else {
		printf("Piniginiu sanaudu atzvilgiu nera skirtumo, kuri terapijos metoda klientas pasirinks.");
	}
	
	int moneyINDpsy = 0;
	int moneyGRPpsy = 0;
	
	countMoneyPsy(queue_psy_i_waiting, &moneyINDpsy, &moneyGRPpsy);
	countMoneyPsy(queue_psy_g_waiting, &moneyINDpsy, &moneyGRPpsy);
	countMoneyPsy(queue_psy_i_working, &moneyINDpsy, &moneyGRPpsy);
	countMoneyPsy(queue_psy_g_working, &moneyINDpsy, &moneyGRPpsy);
	countMoneyPsy(queue_psy_g_HB_working, &moneyINDpsy, &moneyGRPpsy);
	
	printf("\n\nIstaigos uzdarbis:\t\t\t\t\t\t\t\t\t%5d Eur", money_got_institution);
	printf("\nIndividualiu terapiju uzdarbis:\t\t\t\t\t\t\t\t%5d Eur", moneyINDpsy);
	printf("\nGrupiniu terapiju uzdarbis:\t\t\t\t\t\t\t\t%5d Eur", moneyGRPpsy);
	
	printf("\n\n%d) ISVADA: ", ++conclusion_num);
	if (moneyGRPpsy < moneyINDpsy) {
		printf("Istaigai apsimoka tureti daugiau individualiu psichologu.");
	} else if (moneyGRPpsy > moneyINDpsy) {
		printf("Istaigai apsimoka tureti daugiau grupiniu psicholgu.");
	} else {
		printf("Istaigai abu psichologu tipai vienodai svarbus.");
		
	}	
	


	int averagePsi = money_got_institution/(psychologistWaitingInd+psychologistWaitingGrp+psychologistWorkingInd+psychologistWorkingGrp+psychologistWorkingGrpHB);
	printf("\n\nVidutinis vieno psicholgo uzdarbis:\t\t\t\t\t\t\t%5d Eur", averagePsi);
	int averagePsiIND = 0;
	if (moneyINDpsy != 0){
		averagePsiIND = moneyINDpsy/(psychologistWaitingInd+psychologistWorkingInd);
		printf("\nVidutinis individualiai su klientais dirbancio psichologo uzdarbis:\t\t\t%5d Eur", averagePsiIND);
	} else {
		printf("\nVidutinis individualiai su klientais dirbancio psichologo uzdarbis:\t\t\t   dalyba is nulio negalima.");
	}
	
	int averagePsiGRP = 0;
	if (moneyGRPpsy != 0){
		averagePsiGRP = moneyGRPpsy/(psychologistWaitingGrp+psychologistWorkingGrp+psychologistWorkingGrpHB);
		printf("\nVidutinis grupemis su klientais dirbancio psichologo uzdarbis:\t\t\t\t%5d Eur", averagePsiGRP);
	} else {
		printf("\nVidutinis grupemis su klientais dirbancio psichologo uzdarbis:\t\t\t\t   dalyba is nulio negalima.");
	}	


	printf("\n\n%d) ISVADA: ", ++conclusion_num);
	if (averagePsiGRP < averagePsiIND) {
		printf("Psichologams labiau apsimoka su klientais dirbti individualiai.");
	} else if (averagePsiGRP > averagePsiIND) {
		printf("Psichologams labiau apsimoka su klientais dirbti grupese.");
	} else {
		printf("Psichologams ir individualiai, ir su grupemis apsimoka dirbti vienodai.");
	}

	int waitAvrgIND = waiting_ind_total/simulation_len;
	int waitAvrgGRP = (waiting_grp_total+waiting_grp_HB_total)/simulation_len;
	printf("\n\nVidutiniskai eileje laukianciu individualiu klientu skaicius:\t\t\t\t%5d ", waitAvrgIND);
	printClientEnd(waitAvrgIND);
	printf("\nVidutiniskai eileje laukianciu grupiniu klientu skaicius:\t\t\t\t%5d ", waitAvrgGRP);
	printClientEnd(waitAvrgGRP);

	if (waitAvrgIND == 0) {
		printf("\n\n%d) ISVADA: ", ++conclusion_num);
		printf("Istaigai papildomai individualiu psichologu nereikia.");
	} else if (waitAvrgIND > 0) {
		printf("\n\n%d) ISVADA: ", ++conclusion_num);
		if (waitAvrgIND%10 == 1)
			printf("Istaigai dar reiktu bent %d individualiai dirbancio psichologu.", waitAvrgIND);
		else
			printf("Istaigai dar reiktu bent %d individualiai dirbanciu psichologu.", waitAvrgIND);
	}
	
	if (waitAvrgGRP == 0) {
		printf("\n%d) ISVADA: ", ++conclusion_num);
		printf("Istaigai papildomai grupiniu psichologu nereikia.");
	} else if (waitAvrgGRP > 0) {
		int extra_grp_psy_num = round(((float)waitAvrgGRP / ((group_size_new+group_size_old) / 2)));
		if (extra_grp_psy_num == 0)
			++extra_grp_psy_num;
		printf("\n%d) ISVADA: ", ++conclusion_num);
		printf("Istaigai dar reiktu bent %d ", extra_grp_psy_num);
		if(extra_grp_psy_num%10 == 1){
			printf("grupinio psichologo.");
		} else {
			printf("grupiniu psichologu.");
		} 		
		
	}
	
	free(queue_pat_ind_waiting);
	free(queue_pat_grp_waiting);
	free(queue_pat_ind_working);
	free(queue_pat_grp_working);
	free(queue_pat_grp_HB_working);
	free(queue_pat_out);
	
	free(queue_psy_i_waiting);
	free(queue_psy_g_waiting);
	free(queue_psy_i_working);
	free(queue_psy_g_working);
	free(queue_psy_g_HB_working);
	
	return 0;
}