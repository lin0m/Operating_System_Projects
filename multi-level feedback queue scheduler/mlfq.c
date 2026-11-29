/*
Class:          ECE 4130 - Operating Systems
Date Created:   03/04/24
Date Modified:  03/07/24
Group:          Group A5
Members:        Jordan Smith
                Logan Zimmerman
                Lino Mercado-Esquivias
Description:    Seminar 2 - Multi Level Feedback Queue
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BLACK "\033[1;30m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define PURPLE "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"
#define NORMAL "\033[0m"

typedef struct Process{
    int pid;
    int size;
    int run_time;
    int wait_time;
    struct Process* next;
}Process;

typedef struct{
    char* name;
    Process* head;
    Process* tail;
}Queue;

Process* create_process(int new_pid, int new_size){
    Process* new_process = (Process*) malloc(sizeof(Process));
    if (new_process == NULL){
        exit(1);
    }
    new_process->pid = new_pid;
    new_process->size = new_size;
    new_process->run_time = 0;
    new_process->wait_time = 0;
    new_process->next = NULL;
    return new_process;
}

Queue* create_queue(char* name){
    Queue* new_queue = (Queue*) malloc(sizeof(Queue));
    if (new_queue == NULL){
        exit(1);
    }
    new_queue->name = name;
    new_queue->head = NULL;
    new_queue->tail = NULL;
    return new_queue;
}

int add_process(Queue* q, Process* p){
    if (q == NULL){
        return -1;
    }
    
    p->wait_time = 0;
    p->next = NULL;

    if (q->head == NULL){
        q->head = p;
        q->tail = p;
        return 0;
    }

    q->tail->next = p;
    q->tail = p;
    return 0;
}

Process* pop_process(Queue* q){
    if (q == NULL || q->head == NULL){
        return NULL;
    }

    Process* p = q->head;
    if (q->head == q->tail){
        q->head = NULL;
        q->tail = NULL;
        return p;
    }
    q->head = q->head->next;
    p->next = NULL;
    return p;
}

void print_queue(Queue* q){
    Process* p = q->head;

    // Print empty queue
    if (p == NULL){
        printf("%s\n",q->name);
        printf("-------------------------------------------------------");
        printf("-------------------------------------------------------\n\n");
        printf("-------------------------------------------------------");
        printf("-------------------------------------------------------\n\n");
        return;
    }

    // Print non-empty queue
    int process_draw_width = 0;
    char* color_wheel[] = {PURPLE, RED, YELLOW, GREEN, CYAN, PURPLE};
    printf("%s\n",q->name);
    printf("-------------------------------------------------------");
    printf("-------------------------------------------------------\n|");
    int i = 0;
    while (p != NULL){
        process_draw_width = ((p->size* 109.0)/100)-6;
        if (process_draw_width < 0)
            process_draw_width = 0;
        if (p->pid <= 5)
            printf("%s",color_wheel[p->pid%5]);
        else
            printf("%s",color_wheel[(p->pid%5)+1]);
        printf("P%d:%d",p->pid, p->size);
        for (int i= 0; i < process_draw_width; i++){
            printf("-");
        }
        printf(NORMAL"|");
        p = p->next;
        i++;
    }
    printf("\n-------------------------------------------------------");
    printf("-------------------------------------------------------\n\n");
}

void check_runtime(Queue* q0, Queue* q1, int max_runtime){
    Process* p = q0->head;
    Process* temp = q0->head;
    while (p != NULL){
        // demote process at the head
        if (p == q0->head && p->run_time >= max_runtime){
            p = pop_process(q0);
            p->run_time = 0;
            add_process(q1, p);
            p = q0->head;
            continue;
        }
        // demote process not at the head
        else if (p->run_time >= max_runtime){
            temp->next = p->next;
            if (p == q0->tail){
                q0->tail = temp;
                temp->next = NULL;
            }
            p->run_time = 0;
            add_process(q1, p);
            p = temp->next;
            continue;
        }
        if (p == q0->head){
            p = p->next;
            continue;
        }
        else{
            temp = p;
            p = p->next;
        }
    }
}

void check_waittime(Queue* q0, Queue* q1, int time_unit, int max_waittime){
    Process* p = q1->head;
    Process* temp = q1->head;
    while (p != NULL){
        p->wait_time += time_unit;
        // promote process at the head
        if (p == q1->head && p->wait_time >= max_waittime){
            p = pop_process(q1);
            add_process(q0, p);
            p = q1->head;
            continue;
        }
        // promote process not at the head
        if (p->wait_time >= max_waittime){
            while(temp->next != p){
                temp = temp->next;
            }
            if (q1->tail == p){
                q1->tail = temp;
            }
            temp->next = p->next;
            add_process(q0, p);
            p = temp->next;
            temp = q1->head;
            continue;
        }
        p = p->next;
    }
}

int run_process(Queue* q, int time_unit){
    if (q == NULL){
        return -1;
    }

    Process* p = pop_process(q);
    if (p == NULL){
        return -1;
    }
    
    p->size -= time_unit;
    p->run_time += time_unit;
    if (p->size > 0){
        add_process(q, p);
    }
    else {
        free(p);
    }
    return 0;
}

int rr(Queue* q, int time_unit){
    if (q == NULL){
        return -1;
    }
    bool first_iteration = true;
    int queue_size = 0;
    while(1){
        print_queue(q);
        if (run_process(q, time_unit) == 1){
            if (first_iteration){
                printf("Round robin function cannot run since %s is empty.\n", q->name);
            }
            return 0;
        }
        first_iteration = false;
    }
}

int mlfq(Queue* q0, Queue* q1, Queue* q2, int time_unit, int max_runtime, int max_waittime){
    Process* p = q0->head;
    while(1){
        // round robin through highest priority nonempty queue
        p = q0->head;
        if (p != NULL){
            print_queue(q0);
            print_queue(q1);
            print_queue(q2);
            printf(GREEN"#######################################################");
            printf("#######################################################\n\n"NORMAL);
            run_process(q0, time_unit);
            check_waittime(q0, q1, time_unit, max_waittime);
            check_waittime(q1, q2, time_unit, max_waittime);
            check_runtime(q0, q1, max_runtime);
            continue;
        }
        p = q1->head;
        if (p != NULL){
            print_queue(q0);
            print_queue(q1);
            print_queue(q2);
            printf(GREEN"#######################################################");
            printf("#######################################################\n\n"NORMAL);
            run_process(q1, time_unit);
            check_waittime(q1, q2, time_unit, max_waittime);
            check_runtime(q1, q2, max_runtime);
            continue;
        }
        p = q2->head;
        if (p != NULL){
            print_queue(q0);
            print_queue(q1);
            print_queue(q2);
            printf(GREEN"#######################################################");
            printf("#######################################################\n\n"NORMAL);
            run_process(q2, time_unit);
            continue;
        }
        break;
    }
    return 0;
}

int main(){
    int exit_status = 0;
    // mlfq code
    Queue* q0 = create_queue("High Priority Queue");
    Queue* q1 = create_queue("Medium Priority Queue");
    Queue* q2 = create_queue("Low Priority Queue");

    // add_process(q0, create_process(01, 30));
    // add_process(q1, create_process(12, 30));
    // add_process(q2, create_process(23, 30));

    // exit_status = mlfq(q0, q1, q2, 5, 10, 20);

    add_process(q0, create_process(1, 20));
    add_process(q0, create_process(2, 25));

    add_process(q1, create_process(13, 20));
    add_process(q1, create_process(14, 10));

    add_process(q2, create_process(25, 15));
    add_process(q2, create_process(26, 5));
    
    exit_status = mlfq(q0, q1, q2, 5, 15, 20);
    return exit_status;
}