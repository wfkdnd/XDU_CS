#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>

int main(){
    pid_t pid;
    int fd[2];
    int status=pipe(fd);
    if(status==0){
        pid=fork();
        if(pid<0){
            perror("fork失败\n");
        }
        else if(pid==0){
            close(fd[1]);
            char sr[100];
            read(fd[0],sr,sizeof(sr));
            printf("子进程读到信息：%s",sr);
            close(fd[0]);
            exit(0);
        }
        else{
            close(fd[0]);
            char sw[]="这是父进程发送的信息\n";
            write(fd[1],sw,sizeof(sw));
            printf("父进程成功写入信息\n");
            fflush(stdout);
            close(fd[1]);
            wait(NULL);     //等待子进程结束
            exit(0);
        }
    }
}