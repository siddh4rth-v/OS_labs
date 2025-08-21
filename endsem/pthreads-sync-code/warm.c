#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <wait.h>
#include <pthread.h>
#include <unistd.h>

int counter =0;
pthread_mutex_t lock;
pthread_cond_t cond;

void* increment(void* arg){
    // sleep(rand() % 3);
    int a = ((int*)arg)[0];
    int b = ((int*)arg)[1];
    int c = ((int*)arg)[2];
    // int a =  (int)arg;
    for(int i = 0 ; i< c ; i++){
        pthread_mutex_lock(&lock);
        while (counter != b)
        {
            pthread_cond_wait(&cond,&lock);
        }
        printf("hello %d , %d times\n",a,i+1);
        counter ++;
        // printf("hello %d\n",a);
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&lock);
        // printf("hi");
    }
    // printf("hi");
    pthread_exit(NULL);
}

int main(){
    int  n;
    scanf("%d",&n);
    pthread_t threads[n];
    int k[n][3];
    pthread_mutex_init(&lock,NULL);
    pthread_cond_init(&cond,NULL);

    for(int i =0 ; i < n; i++){
        k[i][0] =99999;
        k[i][1] =n;
        k[i][2] =i;
        pthread_create(&threads[i],NULL,increment,&k[i]);
        // pthread_join(threads[i],NULL);
    }

    for(int i=0; i<n ;i++){
        pthread_join(threads[i],NULL);
    }

    // printf("%d",counter);
}