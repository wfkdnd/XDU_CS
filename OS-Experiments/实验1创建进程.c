#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>

int main(){
    pid_t pid;
    char s[100];
    pid=fork();
    if(pid<0){
        perror("fork失败\n");
        exit(1);
    }
    else if(pid==0){
        printf("子进程开始\n");
        FILE *fp=fopen("test_1","w");
        fprintf(fp,"This is a message from child\n");
        fclose(fp);
        printf("子进程成功写入\n");
        exit(0);
    }
    else{
        wait(NULL);
        printf("父进程开始\n");
        FILE *fp=fopen("test_1","r");
        fgets(s,sizeof(s),fp);
        printf("%s",s);
        fclose(fp);
        printf("父进程成功读出\n");
        exit(0);
    }
}
