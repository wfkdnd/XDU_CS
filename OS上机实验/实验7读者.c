#include<stdio.h>
#include<sys/shm.h>
#include<semaphore.h>

#define SHM_KEY 0x2403
#define SHM_SIZE 1024

int main(){
    int shmid=shmget(SHM_KEY,SHM_SIZE,0666);
    if(shmid==-1){
        printf("请先运行写者\n");
        return -1;
    }
    char *ptr=shmat(shmid,NULL,0);

    sem_t *sem=sem_open("/os_sem",0);

    printf("读者等待写者写入\n");
    sem_wait(sem);
    printf("读者读取成功，内容为：%s\n",ptr);

    shmdt(ptr);
    shmctl(shmid,IPC_RMID,NULL);
    sem_close(sem);
    sem_unlink("/os_sem");
    return 0;
}
