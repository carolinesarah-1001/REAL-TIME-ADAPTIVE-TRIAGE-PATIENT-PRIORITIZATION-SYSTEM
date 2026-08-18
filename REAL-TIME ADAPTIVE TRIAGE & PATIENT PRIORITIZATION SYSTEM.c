/******************************************************************************

            REAL-TIME ADAPTIVE TRIAGE & PATIENT PRIORITIZATION SYSTEM.
                                MINI PROJECT
                    I Caroline Sarah - II Year IT

*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

// Triage Urgency Levels
typedef enum {
    RESUSCITATION = 1, // Highest priority (e.g., Cardiac arrest)
    EMERGENCY = 2,     // Severe trauma
    URGENT = 3,        // Fractures, severe pain
    LESS_URGENT = 4,   // Minor injuries
    NON_URGENT = 5     // Cold, minor rash
} TriageCategory;

// Patient Structure
typedef struct {
    int patient_id;
    char name[MAX_NAME];
    int age;
    TriageCategory category;
    int arrival_time;   // Simulated system clock tick at arrival
    int waiting_time;   // Ticks elapsed since arrival
    double priority_score; // Lower score = Higher medical priority
} Patient;

// Priority Queue (Min-Heap) Structure
typedef struct {
    Patient** heap;
    int capacity;
    int size;
} PriorityQueue;

// Function Prototypes
PriorityQueue* createQueue(int capacity);
void calculatePriority(Patient* p, int current_time);
void insertPatient(PriorityQueue* pq, Patient* p);
Patient* extractNextPatient(PriorityQueue* pq);
void updateSystemClock(PriorityQueue* pq, int *current_time);
void displayQueue(PriorityQueue* pq);
const char* getCategoryName(TriageCategory cat);
void freeQueue(PriorityQueue* pq);

// Main Application Loop
int main() {
    int capacity = 20;
    PriorityQueue* triageQueue = createQueue(capacity);
    int system_clock = 0;
    int id_counter = 101;
    int choice;

    printf("===============================================================\n");
    printf("   REAL-TIME ADAPTIVE TRIAGE & PATIENT PRIORITIZATION SYSTEM   \n");
    printf("===============================================================\n");

    while (1) {
        printf("\n[System Clock: %d Ticks]\n", system_clock);
        printf("1. Register New Patient\n");
        printf("2. Treat Next Critical Patient\n");
        printf("3. Display Triage Waiting List\n");
        printf("4. Simulate Time Progression (Ageing Effect)\n");
        printf("5. Exit System\n");
        printf("Select an option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 1) {
            Patient* newPatient = (Patient*)malloc(sizeof(Patient));
            newPatient->patient_id = id_counter++;
            newPatient->arrival_time = system_clock;
            newPatient->waiting_time = 0;

            printf("\nEnter Patient Name: ");
            scanf(" %[^\n]s", newPatient->name);
            printf("Enter Age: ");
            scanf("%d", &newPatient->age);
            
            printf("Select Triage Category:\n");
            printf(" 1 - Resuscitation (Immediate life threat)\n");
            printf(" 2 - Emergency (Critical condition)\n");
            printf(" 3 - Urgent (Stable but urgent)\n");
            printf(" 4 - Less Urgent (Minor)\n");
            printf(" 5 - Non-Urgent (Routine)\n");
            printf("Choice (1-5): ");
            int cat_choice;
            scanf("%d", &cat_choice);
            if(cat_choice < 1 || cat_choice > 5) cat_choice = 5; 
            newPatient->category = (TriageCategory)cat_choice;

            calculatePriority(newPatient, system_clock);
            insertPatient(triageQueue, newPatient);
            printf("\n>> Patient %s registered successfully! ID: %d\n", newPatient->name, newPatient->patient_id);

        } else if (choice == 2) {
            Patient* treated = extractNextPatient(triageQueue);
            if (treated) {
                printf("\n>>> CALLING PATIENT FOR IMMEDIATE TREATMENT <<<\n");
                printf("ID: %d | Name: %s | Age: %d | Category: %s\n", 
                       treated->patient_id, treated->name, treated->age, getCategoryName(treated->category));
                printf("Total Wait Time: %d ticks | Final Priority Score: %.2f\n", 
                       treated->waiting_time, treated->priority_score);
                free(treated);
            }

        } else if (choice == 3) {
            displayQueue(triageQueue);

        } else if (choice == 4) {
            int ticks;
            printf("Enter simulation ticks to advance (e.g., 5): ");
            scanf("%d", &ticks);
            if(ticks > 0) {
                for(int i=0; i<ticks; i++) {
                    updateSystemClock(triageQueue, &system_clock);
                }
                printf("\n>> Clock advanced by %d ticks. Patient priorities recalculated.\n", ticks);
            }

        } else if (choice == 5) {
            printf("\nShutting down Triage System. Initializing data purge...\n");
            break;
        } else {
            printf("\nInvalid option. Try again.\n");
        }
    }

    freeQueue(triageQueue);
    return 0;
}

// Initialize Queue Memory
PriorityQueue* createQueue(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->capacity = capacity;
    pq->size = 0;
    pq->heap = (Patient**)malloc(capacity * sizeof(Patient*));
    return pq;
}

// Adaptive Medical Priority Scoring Algorithm
void calculatePriority(Patient* p, int current_time) {
    p->waiting_time = current_time - p->arrival_time;
    
    // Base priority mapped directly from Clinical Triage Category
    double base_score = (double)p->category * 10.0; 
    
    // Vulnerability Weight (Pediatric & Geriatric patients get priority boosts)
    double age_bonus = 0.0;
    if (p->age < 5 || p->age > 65) {
        age_bonus = 2.5; 
    }

    // Starvation Prevention Factor (Higher wait time drops score, pushing them up the queue)
    double waiting_penalty = (double)p->waiting_time * 1.2;

    p->priority_score = base_score - age_bonus - waiting_penalty;
}

// Swap Helper Function
void swapNodes(Patient** a, Patient** b) {
    Patient* temp = *a;
    *a = *b;
    *b = temp;
}

// Min-Heapify Up (Insertion)
void heapifyUp(PriorityQueue* pq, int index) {
    while (index > 0 && pq->heap[index]->priority_score < pq->heap[(index - 1) / 2]->priority_score) {
        swapNodes(&pq->heap[index], &pq->heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Min-Heapify Down (Extraction)
void heapifyDown(PriorityQueue* pq, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < pq->size && pq->heap[left]->priority_score < pq->heap[smallest]->priority_score)
        smallest = left;

    if (right < pq->size && pq->heap[right]->priority_score < pq->heap[smallest]->priority_score)
        smallest = right;

    if (smallest != index) {
        swapNodes(&pq->heap[index], &pq->heap[smallest]);
        heapifyDown(pq, smallest);
    }
}

// Insert New Patient into Heap
void insertPatient(PriorityQueue* pq, Patient* p) {
    if (pq->size == pq->capacity) {
        pq->capacity *= 2;
        pq->heap = (Patient**)realloc(pq->heap, pq->capacity * sizeof(Patient*));
    }
    pq->heap[pq->size] = p;
    heapifyUp(pq, pq->size);
    pq->size++;
}

// Remove and Return Highest Priority Patient
Patient* extractNextPatient(PriorityQueue* pq) {
    if (pq->size == 0) {
        printf("\n[Notice] No patients in the triage queue.\n");
        return NULL;
    }
    Patient* root = pq->heap[0];
    pq->heap[0] = pq->heap[pq->size - 1];
    pq->size--;
    heapifyDown(pq, 0);
    return root;
}

// Simulates Time Progression and Adaptive Ageing
void updateSystemClock(PriorityQueue* pq, int *current_time) {
    (*current_time)++;
    for (int i = 0; i < pq->size; i++) {
        calculatePriority(pq->heap[i], *current_time);
    }
    // Rebuild heap because relative scores changed due to waiting penalties
    for (int i = (pq->size / 2) - 1; i >= 0; i--) {
        heapifyDown(pq, i);
    }
}

// Print Triage Status Matrix
void displayQueue(PriorityQueue* pq) {
    if (pq->size == 0) {
        printf("\nWaiting list is completely empty.\n");
        return;
    }
    printf("\n---------------------------------------------------------------------------------\n");
    printf("%-6s | %-15s | %-4s | %-15s | %-9s | %-14s\n", "ID", "Name", "Age", "Category", "Wait Time", "Priority Score");
    printf("---------------------------------------------------------------------------------\n");
    for (int i = 0; i < pq->size; i++) {
        Patient* p = pq->heap[i];
        printf("%-6d | %-15s | %-4d | %-15s | %-9d | %-14.2f\n",
               p->patient_id, p->name, p->age, getCategoryName(p->category), p->waiting_time, p->priority_score);
    }
    printf("---------------------------------------------------------------------------------\n");
    printf("(*Note: Lower priority score indicates a higher medical emergency urgency status)\n");
}

// Helper utility to translate enum values
const char* getCategoryName(TriageCategory cat) {
    switch (cat) {
        case RESUSCITATION: return "Resuscitation";
        case EMERGENCY:     return "Emergency";
        case URGENT:        return "Urgent";
        case LESS_URGENT:   return "Less Urgent";
        case NON_URGENT:    return "Non-Urgent";
        default:            return "Unknown";
    }
}

// Memory Cleanup
void freeQueue(PriorityQueue* pq) {
    for (int i = 0; i < pq->size; i++) {
        free(pq->heap[i]);
    }
    free(pq->heap);
    free(pq);
}
