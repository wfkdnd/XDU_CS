#include<stdio.h>
#include<sys/shm.h>
#include<semaphore.h>
#include<fcntl.h>

#define SHM_KEY 0x2403
#define SHM_SIZE 1024

int main(){
    int shmid=shmget(SHM_KEY,SHM_SIZE,IPC_CREAT|0666);
    char *ptr=shmat(shmid,NULL,0);

    sem_t *sem=sem_open("/os_sem",O_CREAT,0666,0);
    
    printf("写者写入内容：");
    fgets(ptr,SHM_SIZE,stdin);
    printf("写者成功写入\n");
    sem_post(sem);

    shmdt(ptr);
    sem_close(sem);
    return 0;
}