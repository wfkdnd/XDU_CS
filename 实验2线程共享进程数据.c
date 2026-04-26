#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>

int global_data=10;     //进程全局数据

int* global_ptr=NULL;   //全局指针

sem_t sem_data,sem_ptr;     //信号量
pthread_mutex_t mutex=PTHREAD_MUTEX_INITIALIZER;    //互斥锁

void* thread_1(void* arg){
    printf("1.线程1开始\n");

    pthread_mutex_lock(&mutex);
    global_data+=10;
    printf("1.经过线程1修改，现在global_data为%d\n",global_data);
    pthread_mutex_unlock(&mutex);

    int thread_1_data=5;
    printf("1.初始线程1中的thread_1_data为%d\n",thread_1_data);
    global_ptr=&thread_1_data;  //全局指针指向thread_1_data
    sem_post(&sem_ptr);

    sem_wait(&sem_data);
    printf("1.线程1发现thread_1_data被修改为%d\n",thread_1_data);

    printf("1.线程1结束\n");
    return NULL;
}

void* thread_2(void* arg){
    printf("2.线程2开始\n");

    pthread_mutex_lock(&mutex);
    global_data+=10;
    printf("2.经过线程2修改，现在global_data为%d\n",global_data);
    pthread_mutex_unlock(&mutex);

    sem_wait(&sem_ptr);
    *global_ptr=15;
    printf("2.线程2成功修改线程1中的thread_1_data\n");
    sem_post(&sem_data);

    printf("2.线程2结束\n");
    return NULL;
}

int main(){
    pthread_t t1,t2;
    sem_init(&sem_data,0,0);
    sem_init(&sem_ptr,0,0);

    printf("初始进程中的global_data为%d\n",global_data);

    if(pthread_create(&t1,NULL,thread_1,NULL)!=0){
        perror("线程1创建失败\n");
    }

    if(pthread_create(&t2,NULL,thread_2,NULL)!=0){
        perror("线程2创建失败\n");
    }

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    sem_destroy(&sem_data);
    sem_destroy(&sem_ptr);
    pthread_mutex_destroy(&mutex);
    
    printf("最终global_data为%d\n",global_data);
    return 0;
}