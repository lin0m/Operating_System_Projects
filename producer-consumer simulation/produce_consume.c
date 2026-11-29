/*
Class:          ECE 4310 - Operating Systems
Date Created:   04/08/24
Date Modified:  04/11/24
Group:          Group A5
Members:        Jordan Smith
                Logan Zimmerman
                Lino Mercado-Esquivias
Description:    Seminar 3 - Pthreads
*/

#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// global variables
#define BLACK "\033[1;30m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define PURPLE "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"
#define NORMAL "\033[0m"

#define MAX_STOCK 100
#define MAX_DELIVERY 20
#define MAX_PURCHASE 5
#define WAITLIST_SIZE 128

int stock = 0;
static int shopping_rate;
static int delivery_rate;
static int consumer_waitlist[WAITLIST_SIZE];
static int producer_waitlist[WAITLIST_SIZE];

static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t stock_not_full = PTHREAD_COND_INITIALIZER;
static pthread_cond_t stock_not_empty = PTHREAD_COND_INITIALIZER;

void print_status(){
    printf(CYAN"Producer Waitlist: "NORMAL);
    for (int i = 1; i < WAITLIST_SIZE; i++){
        if (producer_waitlist[i] == i){
            printf("%03d ", producer_waitlist[i]);
        }
    }
    printf("\n");

    printf(CYAN"Consumer Waitlist: "NORMAL);
    for (int i = 1; i < WAITLIST_SIZE; i++){
        if (consumer_waitlist[i] == i){
            printf("%03d ", consumer_waitlist[i]);
        }
    }
    printf("\n");

    printf(CYAN"Cake Stock \U0001F382: "NORMAL"%d \n", stock);
    printf("-------------------------------------------------------\n\n\n");
}

static void* thread_produce(void* producerID){
    int id = *(int*)producerID;
    int ret;
    while(1){
        int stock_delivered = 0;
        ret = pthread_mutex_lock(&mtx);
        if(ret != 0) return NULL;
        while(stock == MAX_STOCK){
            producer_waitlist[id] = id;
            printf("-------------------------------------------------------\n");
            printf("CHANGE:\n");
            printf(PURPLE"Producer %03d added to waitlist\n\n"NORMAL, id);
            print_status();

            ret = pthread_cond_wait(&stock_not_full, &mtx);
            if(ret != 0) return NULL;

            producer_waitlist[id] = 0;
            printf("-------------------------------------------------------\n");
            printf("CHANGE:\n");
            printf(PURPLE"Producer %03d removed from waitlist\n\n"NORMAL, id);
            print_status();
        }
        stock_delivered = rand() % 20 + 1;
        if(stock + stock_delivered >= MAX_STOCK){
            stock_delivered = MAX_STOCK - stock;
        }
        stock = stock + stock_delivered;
        printf("-------------------------------------------------------\n");
        printf("CHANGE:\n");
        printf("Producer %03d:"GREEN"+%d\U0001F382\n\n"NORMAL, id, stock_delivered);
        print_status();
        ret = pthread_mutex_unlock(&mtx);
        if(ret != 0) return NULL;
        ret = pthread_cond_signal(&stock_not_empty);
        if(ret != 0) return NULL;
        sleep(delivery_rate);
    }
    free(producerID);
    return NULL;
}

static void* thread_consume(void* consumerID){
    int id = *(int*)consumerID;
    int ret;
    while(1){
        int stock_purchased = 0;
        ret = pthread_mutex_lock(&mtx);
        if(ret != 0) return NULL;
        while(stock == 0){
            consumer_waitlist[id] = id;
            printf("-------------------------------------------------------\n");
            printf("CHANGE:\n");
            printf(PURPLE"Consumer %03d added to waitlist\n\n"NORMAL, id);
            print_status();

            ret = pthread_cond_wait(&stock_not_empty, &mtx);
            if(ret != 0) return NULL;

            consumer_waitlist[id] = 0;
            printf("-------------------------------------------------------\n");
            printf("CHANGE:\n");
            printf(PURPLE"Consumer %03d removed from waitlist\n\n"NORMAL, id);
            print_status();
        }
        stock_purchased = rand() % 5 + 1;
        if(stock - stock_purchased < 0){
            stock_purchased = stock;
        }
        stock = stock - stock_purchased;
        printf("-------------------------------------------------------\n");
        printf("CHANGE:\n");
        printf("Consumer %03d: "RED"-%d\U0001F382\n\n"NORMAL, id, stock_purchased);
        print_status();
        ret = pthread_mutex_unlock(&mtx);
        if(ret != 0) return NULL;
        ret = pthread_cond_signal(&stock_not_full);
        if(ret != 0) return NULL;
        sleep(shopping_rate);
    }
    return NULL;
}

int main(int argc, char* argv[]){
    srand(time(NULL));
    int number_of_consumers;
    int number_of_producers;
    
    printf("Enter number of consumers:");
    scanf("%d", &number_of_consumers);
    printf("\nEnter number of producers:");
    scanf("%d", &number_of_producers);
    printf("\nEnter customer shopping rate in seconds:");
    scanf("%d", &shopping_rate);
    printf("\nEnter producer delivery rate in seconds:");
    scanf("%d", &delivery_rate);

    if (number_of_consumers > WAITLIST_SIZE-1 || number_of_producers >  WAITLIST_SIZE-1){
        printf("Error: Number of consumers/producers cannot exceed waitlist size of %d\n", WAITLIST_SIZE);
        exit(1);
    }

    pthread_t consumers[number_of_consumers];
    pthread_t producers[number_of_producers];

    for(int i = 0; i<number_of_consumers; i++)
    {   
        int* consumerID = malloc(sizeof(int));
        *consumerID = i+1;
        pthread_create(&consumers[i], NULL, &thread_consume, consumerID);
    }

    for(int i = 0; i<number_of_producers; i++)
    {   
        int* producerID = malloc(sizeof(int));
        *producerID = i+1;
        pthread_create(&producers[i], NULL, &thread_produce, producerID);
    }

    for(int i = 0; i<number_of_consumers; i++){
        pthread_join(consumers[i], NULL);
    }

    for(int i = 0; i<number_of_producers; i++){
        pthread_join(producers[i], NULL);
    }

    return 0;
}