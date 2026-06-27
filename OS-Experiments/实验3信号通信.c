#include<stdio.h>
#include<stdlib.h>
#include<signal.h>
#include<unistd.h>
#include<sys/types.h>

void handler(int sig){
    if(sig==SIGUSR1){
        printf("父进程收到信号\n");
    }
}

int main(){
    pid_t pid;
    signal(SIGUSR1,handler);
    pid=fork();
    if(pid<0){
        perror("fork失败\n");
        exit(1);
    }
    else if(pid==0){
        printf("子进程开始\n");
        sleep(1);   //防止子进程运行太快导致发送信号时父进程还没到pause
        printf("子进程发送信号\n");
        kill(getppid(),SIGUSR1);
        printf("子进程结束\n");
        exit(0);
    }
    else{
        pause();    //等待信号
        printf("父进程结束\n");
        exit(0);
    }
}