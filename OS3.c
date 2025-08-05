#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MEMORY_SIZE 60
#define PROCESS_COUNT 3
#define PROCESS_MEMORY_SIZE (MEMORY_SIZE / PROCESS_COUNT)

long memory[MEMORY_SIZE];

char variableNames[PROCESS_COUNT][PROCESS_MEMORY_SIZE][MAX_LINE_LENGTH];

typedef struct {
    int id;
    int state;
    int priority;
    int pc;
    int memoryLowerBound;
    int memoryUpperBound;
} PCB;

typedef struct {
    char instructions[PROCESS_MEMORY_SIZE][MAX_LINE_LENGTH];
    int instructionCount;
    PCB pcb;
    bool blocked;
} Process;

Process processes[PROCESS_COUNT];

bool userInputMutex = false;
bool userOutputMutex = false;
bool fileMutex = false;

typedef struct QueueNode {
    Process *process;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

Queue readyQueue;
Queue blockedQueue;

typedef struct {
    bool unlocked;
    int ownerId;
    Queue blocked;
} Mutex;


Mutex fileMut;
Mutex inputMut;
Mutex outputMut;

void enqueue(Queue *queue, Process *process) {
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    newNode->process = process;
    newNode->next = NULL;
    if (queue->rear == NULL) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

Process* dequeue(Queue *queue) {
    if (queue->front == NULL) {
        return NULL;
    }
    QueueNode *temp = queue->front;
    Process *process = temp->process;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return process;
}

int getMemoryPosition(Process *process, const char *varName) {
    for (int i = 0; i < PROCESS_MEMORY_SIZE; i++) {
        if (strcmp(variableNames[process->pcb.id][i], varName) == 0) {
            return process->pcb.memoryLowerBound + i;
        } else if (variableNames[process->pcb.id][i][0] == '\0') { // If empty spot, use it
            strcpy(variableNames[process->pcb.id][i], varName);
            return process->pcb.memoryLowerBound + i;
        }
    }
    return -1; // Return -1 if no position is found
}

void readProgramFile(const char *filename, Process *process, int processId, int lowerBound) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    int i = 0;
    while (fgets(process->instructions[i], MAX_LINE_LENGTH, file)) {
        process->instructions[i][strcspn(process->instructions[i], "\n")] = '\0';
        i++;
    }
    process->instructionCount = i;
    process->pcb.id = processId;
    process->blocked=false;
    process->pcb.state = 0;
    process->pcb.priority = 1;
    process->pcb.pc = 0;
    process->pcb.memoryLowerBound = lowerBound;
    process->pcb.memoryUpperBound = lowerBound + PROCESS_MEMORY_SIZE - 1;

    fclose(file);
}

void initializeProcesses() {
    readProgramFile("Program_1.txt", &processes[0], 0, 0 * PROCESS_MEMORY_SIZE);
    readProgramFile("Program_2.txt", &processes[1], 1, 1 * PROCESS_MEMORY_SIZE);
    readProgramFile("Program_3.txt", &processes[2], 2, 2 * PROCESS_MEMORY_SIZE);

  
}


bool isNumber(const char *str) {
    while (*str) {
        if (!isdigit(*str)) return false;
        str++;
    }
    return true;
}

char* getStringFromMemory(int pos) {
    return (char*)&memory[pos];
}

void checkIfChar(int value) {
    if (isalpha(value)) {
        printf("The value is a character: %c\n", value);
    } else {
        printf("The value is not a character.\n");
    }
}
void moveAndClearMutexBlockedQueues() {
    Mutex *mutexes[] = {&inputMut, &outputMut, &fileMut};
    for (int i = 0; i < sizeof(mutexes) / sizeof(mutexes[0]); i++) {
        while (mutexes[i]->blocked.front != NULL) {
            Process *process = dequeue(&mutexes[i]->blocked);
            enqueue(&blockedQueue, process);
        }
    }
}

void executeInstruction(Process *process) {
    //bool blocked=false;
    char *instruction = process->instructions[process->pcb.pc];
    printf("Process %d executing instruction: %s\n", process->pcb.id, instruction);
    process->pcb.pc++;

    char command[MAX_LINE_LENGTH];
    char arg1[MAX_LINE_LENGTH];
    char arg2[MAX_LINE_LENGTH];
    char arg3[MAX_LINE_LENGTH];
    char input[MAX_LINE_LENGTH];

    sscanf(instruction, "%s %s %s %s", command, arg1, arg2, arg3);

    if (strcmp(command, "assign") == 0) {
        //printf("aonfejnirjenijer:%s\n",command);
        int pos = getMemoryPosition(process, arg1);
        if (pos == -1) {
            printf("Error: Not enough memory for variables.\n");
            return;
        }
        if (strcmp(arg2, "input") == 0) {
            
            printf("Process %d: Please enter a value for %s: ", process->pcb.id, arg1);
            scanf("%s", input);
            if (isNumber(input)) {
                memory[pos] = atoi(input);
            } else {
                // Assuming the requirement is to store strings directly
                strncpy((char*)&memory[pos], input, sizeof(long)  );
                ((char*)&memory[pos])[sizeof(long)] = '\0';
            }
        } else if (strcmp(arg2, "readfile") == 0) {
            //int pos = getMemoryPosition(process, arg1);
            FILE *file = fopen(getStringFromMemory(getMemoryPosition(process, arg3)), "r");
            if (file) {
                
                char buffer[MAX_LINE_LENGTH];

                fgets(buffer, MAX_LINE_LENGTH, file);
                printf("mvonoivnroenjn0987654567890987654567890,%s\n",arg1);
                fclose(file);
                if (isNumber(buffer)) {
                    memory[pos] = atoi(buffer);
                } else {
                // Assuming the requirement is to store strings directly
                    strncpy((char*)&memory[pos], buffer, sizeof(long)  );
                    ((char*)&memory[pos])[sizeof(long)] = '\0';
            }
            } else {
                perror("Error opening file");
            }
        } else {
            int pos2 = getMemoryPosition(process, arg2);
            if (pos != -1) {
            char *valueAsString = getStringFromMemory(pos2);
            bool isNumeric = true;
            for (int i = 0; valueAsString[i] != '\0'; i++) {
                if (!isdigit(valueAsString[i])) {
                    isNumeric = false;
                    break;
                }
            }
            if (isNumeric) {
                memory[pos]=memory[pos2];
            } else {
                memory[pos]=(long int)valueAsString;
            }
        }
    }
     }else if (strcmp(command, "print") == 0) {
        int pos = getMemoryPosition(process, arg1);
        if (pos != -1) {
        char *valueAsString = getStringFromMemory(pos);
        bool isNumeric = true;
        for (int i = 0; valueAsString[i] != '\0'; i++) {
            if (!isdigit(valueAsString[i])) {
                
                isNumeric = false;
                break;
            }
        }
        if (isNumeric) {
            printf("Process:%d : %ld\n", process->pcb.id,memory[pos]);
        } else {
            printf("Process : %d :%s\n", process->pcb.id, valueAsString);
        }
        } else {
            printf("Error: Variable %s not found.\n", arg1);
        }
    } else if (strcmp(command, "writeFile") == 0) {
        FILE *file = fopen(getStringFromMemory(getMemoryPosition(process, arg1)), "w");
        if (file) {
            if (isNumber(getStringFromMemory(getMemoryPosition(process, arg2)))) {
                int number = atoi(getStringFromMemory(getMemoryPosition(process, arg2)));
                fprintf(file, "%d", number);
            } else {
                fprintf(file, "%s", getStringFromMemory(getMemoryPosition(process, arg2)));//////////////////////////////check
            }
            fclose(file);
        } else {
            perror("Error opening file");
        }
    } else if (strcmp(command, "readFile") == 0) {
        FILE *file = fopen(getStringFromMemory(getMemoryPosition(process, arg1)), "r");
        if (file) {
            char buffer[MAX_LINE_LENGTH];
            fgets(buffer, MAX_LINE_LENGTH, file);
            fclose(file);
            int pos = getMemoryPosition(process, arg2);
            if (pos != -1) {
                memory[pos] = atoi(buffer);
            } else {
                printf("Error: Variable %s not found.\n", arg2);
            }
        } else {
            perror("Error opening file");
        }
    } else if (strcmp(command, "printFromTo") == 0) {
        int startPos = getMemoryPosition(process, arg1);
        int endPos = getMemoryPosition(process, arg2);
        if (startPos != -1 && endPos != -1) {
            int start = memory[startPos];
            int end = memory[endPos];
            for (int i = start; i <= end; i++) {
                printf("%d\n", i);
            }
        } else {
            printf("Error: Variable not found.\n");
        }
    }  else if (strcmp(command, "semWait") == 0) {
        if (strcmp(arg1, "userInput") == 0) {
            if (inputMut.unlocked) {
                inputMut.unlocked = false;
                inputMut.ownerId = process->pcb.id;
            } else {
                enqueue(&inputMut.blocked, process);
                //enqueue(&blockedQueue, process);
                process->blocked = true;
            }
        } else if (strcmp(arg1, "userOutput") == 0) {
            if (outputMut.unlocked) {
                outputMut.unlocked = false;
                outputMut.ownerId = process->pcb.id;
            } else {
                enqueue(&outputMut.blocked, process);
                //enqueue(&blockedQueue, process);
                process->blocked = true;
            }
        } else if (strcmp(arg1, "file") == 0) {
            if (fileMut.unlocked) {
                fileMut.unlocked = false;
                fileMut.ownerId = process->pcb.id;
            } else {
                enqueue(&fileMut.blocked, process);
                //enqueue(&blockedQueue, process);
                process->blocked = true;
            }
        }
    } else if (strcmp(command, "semSignal") == 0) {
        if (strcmp(arg1, "userInput") == 0) {
            if (inputMut.blocked.front != NULL) {
                Process *nextProcess = dequeue(&inputMut.blocked);
                enqueue(&readyQueue, nextProcess);
                nextProcess->blocked = false;
            } else {
                inputMut.unlocked = true;
                //inputMut.ownerId = -1;
            }
        } else if (strcmp(arg1, "userOutput") == 0) {
            if (outputMut.blocked.front != NULL) {
                Process *nextProcess = dequeue(&outputMut.blocked);
                enqueue(&readyQueue, nextProcess);
                nextProcess->blocked = false;
            } else {
                outputMut.unlocked = true;
                //outputMut.ownerId = -1;
            }
        } else if (strcmp(arg1, "file") == 0) {
            if (fileMut.blocked.front != NULL) {
                Process *nextProcess = dequeue(&fileMut.blocked);
                enqueue(&readyQueue, nextProcess);
                nextProcess->blocked = false;
            } else {
                fileMut.unlocked = true;
                //fileMut.ownerId = -1;
            }
        }
    }
    //moveAndClearMutexBlockedQueues();
}

void runProcess(Process *process) {
    while (process->pcb.pc < process->instructionCount) {
        executeInstruction(process);
    }
    process->pcb.state = 3;
}

void printMemoryState() {                               
    printf("Memory State:\n");
    for (int i = 0; i < MEMORY_SIZE; i++) {
        printf("%d: %ld\n", i, memory[i]);
    }
    printf("\n");
}

void printQueueState() {
    printf("Queue States:\n");
    for (int i = 0; i < 1; i++) {
        printf("Ready Queue 1: ");
        QueueNode *current = readyQueue.front;
        while (current) {
            printf("P%d ", current->process->pcb.id);
            current = current->next;
        }
        printf("\n");
    }
    printf("Blocked Queue: ");
    QueueNode *current = blockedQueue.front;
    while (current) {
        printf("P%d ", current->process->pcb.id);
        current = current->next;
    }
    printf("\n\n");
}



void printQueue(Queue *queue, const char *name) {
    QueueNode *current = queue->front;
    printf("%s Queue: [", name);
    while (current != NULL) {
        printf("P%d", current->process->pcb.id);
        current = current->next;
        if (current != NULL) {
            printf(", ");
        }
    }
    printf("]\n");
}

void printMemory() {
    printf("Memory: [");
    for (int i = 0; i < MEMORY_SIZE; i++) {
        if (i % PROCESS_MEMORY_SIZE == 0 && i != 0) {
            printf(" | ");
        }
        printf("%ld", memory[i]);
        if (i != MEMORY_SIZE - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}
void updateBlockedFlags() {
    Mutex *mutexes[] = {&inputMut, &outputMut, &fileMut};
    for (int i = 0; i < sizeof(mutexes) / sizeof(mutexes[0]); i++) {
        QueueNode *currentNode = mutexes[i]->blocked.front;
        while (currentNode != NULL) {
            currentNode->process->blocked = true;
            currentNode = currentNode->next;
        }
    }
}


void runRoundRobin(int timeQuantum, int arrivalTimes[PROCESS_COUNT]) {
    int clockCycle = 0;
    bool flag[PROCESS_COUNT];
    for (int j = 0; j < PROCESS_COUNT; j++) {
        flag[j] = false;
    }
    for (int i = 0; i < PROCESS_COUNT; i++) {
    if (clockCycle == arrivalTimes[i] && flag[i] != true) {
        enqueue(&readyQueue, &processes[i]);
        flag[i] = true;
    }
}

    while (readyQueue.front != NULL || blockedQueue.front != NULL) { // Adjust loop condition as needed
        // Check for new process arrivals
        updateBlockedFlags();
        for (int i = 0; i < PROCESS_COUNT; i++) {
            if (clockCycle == arrivalTimes[i] & flag[i]!=true) {
                enqueue(&readyQueue, &processes[i]);
                flag[i]=true;
            }
        }
        printf("clockCycle %d\n",clockCycle);
        
        printQueue(&readyQueue, "Ready");
        printQueue(&blockedQueue, "Blocked");

        Process *currentProcess = dequeue(&readyQueue);

        if (currentProcess != NULL) {
            printf("Currently executing process: P%d\n", currentProcess->pcb.id);
            int timer = 0;
            //printf("timer < timeQuantum: P%d\n", timer < timeQuantum);
            //printf("currentProcess->pcb.pc < currentProcess->instructionCount: P%d\n",currentProcess->pcb.pc < currentProcess->instructionCount);
            //printf("!currentProcess->blocked: P%d\n", !currentProcess->blocked);

            while (timer < timeQuantum && currentProcess->pcb.pc < currentProcess->instructionCount && !currentProcess->blocked ) {
                //printf("el donya mal7ash ma3na");
                executeInstruction(currentProcess);
                timer++;
                clockCycle++;
                printMemory();
                for (int i = 0; i < PROCESS_COUNT; i++) {
                if (clockCycle == arrivalTimes[i] & flag[i]!=true) {
                    enqueue(&readyQueue, &processes[i]);
                    flag[i]=true;
                    }
                }
            }
            if (currentProcess->pcb.pc < currentProcess->instructionCount && !currentProcess->blocked) {
                enqueue(&readyQueue, currentProcess);
            }
            else if (currentProcess->blocked)
            {
                enqueue(&blockedQueue, currentProcess);
            }
            
        } else {
            clockCycle++;
            for (int i = 0; i < PROCESS_COUNT; i++) {
                    //printf("rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr");
                if (clockCycle == arrivalTimes[i] & flag[i]!=true) {
                //printf("ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
                enqueue(&readyQueue, &processes[i]);
                flag[i]=true;
                    }
                }
        }
        if(readyQueue.front == NULL || blockedQueue.front != NULL){
            enqueue(&readyQueue,    dequeue(&blockedQueue)            );
        }
    }
}

int main() {
    readyQueue.front = readyQueue.rear = NULL;
    blockedQueue.front = blockedQueue.rear = NULL;

    fileMut.unlocked = true;
    inputMut.unlocked = true;
    outputMut.unlocked = true;

    initializeProcesses();

    int timeQuantum;
    int arrivalTimes[PROCESS_COUNT];

    // Get user input for time quantum
    printf("Enter the time quantum: ");
    scanf("%d", &timeQuantum);

    // Get user input for arrival times
    for (int i = 0; i < PROCESS_COUNT; i++) {
        printf("Enter arrival time for process %d: ", i + 1);
        scanf("%d", &arrivalTimes[i]);
    }

    runRoundRobin(timeQuantum, arrivalTimes);

    return 0;
}
