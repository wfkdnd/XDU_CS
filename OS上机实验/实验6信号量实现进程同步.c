#include<stdio.h>
#include<stdlib.h>
#include<sys/ipc.h>
#include<sys/sem.h>
#include<sys/shm.h>
#include<unistd.h>
#include<time.h>
#include<signal.h>

#define BUFFER_SIZE 5

#define SEM_KEY IPC_PRIVATE 
#define SHM_KEY IPC_PRIVATE

union semun{
    int val;
    struct  semid_ds *buf;
    unsigned short *array; 
};

void p(int sem_id,int sem_num){
    struct sembuf sb={sem_num,-1,SEM_UNDO};
    semop(sem_id,&sb,1);
}

void v(int sem_id,int sem_num){
    struct sembuf sb={sem_num,1,SEM_UNDO};
    semop(sem_id,&sb,1);
}

int main(){
    //设置3个信号量，分别是：0-S1,1-S2,2-mutex
    int semid=semget(SEM_KEY,3,IPC_CREAT|0666);

    union semun signal[3];
    signal[0].val=BUFFER_SIZE;
    signal[1].val=0;
    signal[2].val=1;
    for(int i=0;i<3;i++){
        semctl(semid,i,SETVAL,signal[i]);
    }

    int shmid=shmget(SHM_KEY,sizeof(int),IPC_CREAT|0666);
    int *num=(int*)shmat(shmid,NULL,0);
    *num=0;     //缓冲区原始产品数量为0

    pid_t p1,p2;
    p1=fork();
    if(p1<0){
        perror("p1:fork失败\n");
    }
    else if(p1==0){
        //生产者进程
        srand(time(NULL)^getpid());
        int *num=(int*)shmat(shmid,NULL,0);
        while(1){
            usleep((5+rand()%16)*100000);   //模拟生产产品耗费时间(0.5~2.0s)
            p(semid,0);     //p(S1)
            p(semid,2);     //p(mutex)
            (*num)++;
            printf("生产者生产了一个产品，现在缓冲区内有%d个产品\n",*num);
            v(semid,2);     //v(mutex)
            v(semid,1);     //v(S2)
        }
    }
    p2=fork();
    if(p2<0){
        perror("p2:fork失败\n");
    }
    else if(p2==0){
        //消费者进程
        srand(time(NULL)^getpid());
        int *num=(int*)shmat(shmid,NULL,0);
        while(1){
            p(semid,1);     //p(S2)
            p(semid,2);     //p(mutex)
            (*num)--;
            printf("消费者消费了一个产品，现在缓冲区内有%d个产品\n",*num);
            v(semid,2);     //v(mutex)
            v(semid,0);     //v(S1)
            usleep((8+rand()%16)*100000);   //模拟消费产品耗费时间(0.8~2.3s)
        }
    }

    //20秒后实验结束
    sleep(20);      
    kill(p1,SIGKILL);
    kill(p2,SIGKILL);
    semctl(semid,0,IPC_RMID);
    shmctl(shmid,IPC_RMID,NULL);
    return 0;
}   