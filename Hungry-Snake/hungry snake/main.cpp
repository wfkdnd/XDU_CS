#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <wchar.h>
#include <locale.h>
#include <WinUser.h>
#include <conio.h>
#include <time.h>

void printsnake(void);
void position(short x, short y);
void welcometogame(void);
void init(void);
void color(short x);
void createborder(void);
void createMap(void);
void scoreandtips(void);
void File_out(void);
void initsnake(void);
void createfood(void);
int bitself(int x, int y);
int cantcrosswall(int x, int y);
void drawsnake(int flag);
void snakemove(int x, int y);
void keyboardControl(void);
void createwall(void);
void speedup(void);
void speeddown(void);
void exitWindow(void);
void game(void);
void explanation(void);
void eatfood(int x, int y);
void judge(int x, int y);
void autorun(int x, int y);

#define UP 'w'
#define DOWN 's'
#define RIGHT 'd'
#define LEFT 'a'
#define SpeedUp 'q'
#define SpeedDown 'e'
#define ESC 27
#define SPACE 32

#define WALL 1
#define FOOD 2
#define SnakeBody 3

typedef struct  //主页面的蛇的结构体定义
{
    int x;
    int y;
}SNAKE;

typedef struct  //游戏中蛇的结构体定义
{
    int x;  //蛇头位置
    int y;
    int len;    //蛇身的长度
}HEAD;

typedef struct  //蛇身的结构体定义
{
    int x;  //某节蛇身的位置
    int y;
}BODY;

int flag[50][50];   //每格的状态
int sleeptime = 320;    //初始时间间隔
int speed = 4;  //初始速度
int score = 0;  //初始分数为0
int add = 2;    //初始每次得分为2
int maxScore;   //最高记录
HEAD head;
BODY body[48 * 48];


int main()
{
    init();
    File_out();
    welcometogame();
}

void printsnake(void)   //打印主页面的蛇与艺术字“snake”
{
    setlocale(LC_ALL, "");  // 定义一个宽字符变量并初始化
    wchar_t snake_head = L'■';
    wchar_t snake_body = L'□';
    SNAKE snake[17];
    int i = 1;
    color(6);   //黄色
    snake[0].x = 56;
    snake[0].y = 20;
    position(snake[0].x, snake[0].y);
    wprintf(L"%lc", snake_head);    //蛇头
    for (;i < 17;i += 1)
    {
        snake[i].x = (snake[i - 1].x) + 2;
        snake[i].y = snake[0].y;
        position(snake[i].x, snake[i].y);
        wprintf(L"%lc", snake_body);    //蛇身 
    }
    //打印“snake”
    color(2);   //绿色
    position(56, 10);
    printf(" ____   _   _    ____   __  _  ___ ");
    position(56, 11);
    printf("/ ___| | \\ | |  / _  \\ || // ||---");
    position(56, 12);
    printf(" \\___ \\|  \\| | | |_| | ||//  ||___");
    position(56, 13);
    printf("  ___) || |\\   |  _  | ||\\\\  ||---");
    position(56, 14);
    printf("|____/ |_| \\_| |_| |_| || \\\\ ||___");

}

void position(short x, short y) //获得控制台上的坐标
{
    COORD pos = { x,y };
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(handle, pos);
}

void color(short x)     //调颜色
{
    if (x >= 0 && x <= 15)
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), x);
    }
    else
    {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }
}

void createborder(void)     //打印主页面、说明页面和失败页面的边界
{
    setlocale(LC_ALL, "");
    wchar_t wall = L'□';
    position(0, 0);
    int i;
    color(11);
    //上边界
    for (i = 0;i < 150;i += 2)
    {

        wprintf(L"%lc", wall);
    }
    position(0, 49);
    //下边界
    for (i = 0;i < 150;i += 2)
    {
        wprintf(L"%lc", wall);
    }
    //左边界&右边界
    for (i = 1;i < 49;i++)
    {
        position(0, i);
        wprintf(L"%lc", wall);
        position(148, i);
        wprintf(L"%lc", wall);
    }
}

void welcometogame(void)
{
    createborder();
    printsnake();
    color(12);  //淡红色
    position(66, 27);
    printf("贪 吃 蛇 游 戏");
    color(15);   //亮白色
    position(68, 31);
    printf("按1进入游戏");
    position(64, 33);
    printf("按2进入游戏说明界面");
    position(67, 35);
    printf("按esc退出游戏");
    if (_getch() == '1')
    {
        game();     //进入游戏
    }
    else if (_getch() == '2')
    {
        explanation();  //说明界面
    }
    else if (_getch() == ESC)   //按esc退出
    {
        system("cls");
        exit(0);
    }
}

void init(void)
{
    system("mode con cols=150 lines=50");
    system("title 贪吃蛇");
    //隐藏光标
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO CursorInfo;
    GetConsoleCursorInfo(handle, &CursorInfo);
    CursorInfo.bVisible = false;
    SetConsoleCursorInfo(handle, &CursorInfo);
}

void explanation(void)  //说明界面
{
    system("cls");
    createborder();
    color(14);  //淡黄色
    position(2, 1);
    printf("游戏说明：");
    color(15);  //亮白色
    position(2, 3);
    printf("1.按WASD来控制蛇的移动方向；");
    position(2, 4);
    printf("2.按Q或者吃到食物时蛇会加速，同时每次吃到食物的得分也会加2；");
    position(2, 5);
    printf("3.按E蛇会减速，同时每次吃到食物的得分也会减2；");
    position(2, 6);
    printf("4.初始速度为4，最低速度为1，最高速度为26；");
    position(2, 7);
    printf("5.初始状态下每次吃到食物的得分为2，若速度小于初始速度，每次得分为1；");
    position(2, 8);
    printf("6.记住不要一直按着一个键不放！否则可能出bug！");
    position(2, 9);
    printf("7.想休息的时候可以按空格键暂停。");
    position(2, 11);
    printf("当前最高记录为：");
    color(12);  //淡红色
    printf("%d", maxScore);
    color(15);
    position(2, 12);
    printf("了解了操作和规则就开始吧！按1进入游戏，按esc回到主界面");
    int t = _getch();
    if (t == '1')
    {
        game();     //进入游戏
    }
    else if (t == ESC)
    {
        system("cls");
        welcometogame();     //按esc回到主界面
    }
}

void game(void)     //开始游戏
{
    createMap();
    initsnake();
    drawsnake(1);
    createfood();
    createwall();
    keyboardControl();
}

void createwall(void)       //将游戏中的墙的状态改为WALL
{
    for (int i = 0;i < 50;i++)
    {
        flag[i][0] = 1;
        flag[i][49] = 1;
    }
    for (int i = 1;i < 49;i++)
    {
        flag[0][i] = 1;
        flag[49][i] = 1;
    }
}

void createMap(void)    //生成游戏中的墙
{
    system("cls");
    setlocale(LC_ALL, "");
    wchar_t wall = L'□';
    position(0, 0);
    int i;
    color(11);
    //上边界
    for (i = 0;i < 100;i += 2)
    {

        wprintf(L"%lc", wall);
    }
    position(0, 49);
    //下边界
    for (i = 0;i < 100;i += 2)
    {
        wprintf(L"%lc", wall);
    }
    //左边界&右边界
    for (i = 1;i < 49;i++)
    {
        position(0, i);
        wprintf(L"%lc", wall);
        position(98, i);
        wprintf(L"%lc", wall);
    }
}

void scoreandtips(void)     //游戏中的分数显示及提示等
{
    color(15);
    position(100, 1);
    printf("目前得分：%d", score);
    position(100, 2);
    printf("当前吃一个食物的得分：%d", add);
    printf("  ");
    position(100, 3);
    printf("当前速度：%d", speed);
    printf("  ");
    position(100, 4);
    printf("目前最高记录：");
    color(12);
    if (score < maxScore)   //如果目前没有破纪录，显示记录
    {
        printf("%d", maxScore);
    }
    else     //破了记录，实时显示当前分数，即当前记录
    {
        printf("%d", score);
    }
}

void File_out(void)     //读取maxScore
{
    FILE* fp;
    int t;
    t = fopen_s(&fp, "save.txt", "r");
    if (t == 0)
    {
        fseek(fp, 0, SEEK_SET);
        fscanf_s(fp, "%d", &maxScore);
        fclose(fp);
    }
    else
    {
        maxScore = 0;
    }
}

void initsnake(void)    //初始化蛇
{
    head.len = 3;   //初始身体长度
    head.x = 48;
    head.y = 24;    //初始头位置
    body[0].x = head.x;
    body[0].y = head.y + 1;
    body[1].x = head.x;
    body[1].y = head.y + 2;
    body[2].x = head.x;
    body[2].y = head.y + 3;
    //设置蛇身状态
    flag[body[0].x / 2][body[0].y] = SnakeBody;
    flag[body[1].x / 2][body[1].y] = SnakeBody;
    flag[body[2].x / 2][body[2].y] = SnakeBody;
}

void createfood(void)
{
    setlocale(LC_ALL, "");  // 定义一个宽字符变量并初始化
    wchar_t food = L'★';
    int i, j;
    do
    {
        //随机生成食物
        srand((unsigned int)time(NULL));
        i = rand() % 48 + 1;
        j = rand() % 48 + 1;
    } while (flag[i][j] != 0);
    flag[i][j] = FOOD;      //设置食物状态
    color(12);
    position(i * 2, j);
    wprintf(L"%lc", food);      //打印食物
}

void eatfood(int x, int y)
{
    if (flag[(head.x) / 2][head.y] == FOOD)     //吃了食物
    {
        head.len++;
        score += add;
        speedup();
        createfood();
    }
}

int bitself(int x, int y)   //咬到自己，是返回1
{
    if (flag[(head.x + x) / 2][head.y + y] == SnakeBody)
    {
        return 1;
    }
    return 0;
}
int cantcrosswall(int x, int y)     //撞到墙，是返回1
{
    if (flag[(head.x) / 2][head.y] == WALL)
    {
        return 1;
    }
    return 0;
}

void speedup(void)      //加速
{
    position(100, 5);
    printf("              ");       //达到最慢后加速清除“已减速到最慢！”
    if (sleeptime > 100)    //最快速度时时间间隔为100
    {
        sleeptime -= 10;
        speed++;
        if (sleeptime < 320)
        {
            add += 2;
        }
        else if (sleeptime == 320)
        {
            add = 2;
        }
    }
    else
    {
        color(12);
        position(100, 5);
        printf("已加速到最快！");
    }
}

void speeddown(void)    //减速
{
    position(100, 5);
    printf("              ");           //达到最快后减速清除“已加速到最快！”
    if (sleeptime < 350)    //最慢速度时时间间隔为350
    {
        sleeptime += 10;
        speed--;
        if (sleeptime > 320)    //时间间隔大于320时每次得1分
        {
            add = 1;
        }
        else
        {
            add -= 2;
        }
    }
    else
    {
        color(12);
        position(100, 5);
        printf("已减速到最慢！");
    }

}

void drawsnake(int flag)    //打印蛇与覆盖蛇
{
    if (flag == 1)  //打印
    {
        setlocale(LC_ALL, "");  // 定义一个宽字符变量并初始化
        wchar_t snake_head = L'■';
        wchar_t snake_body = L'□';
        color(6);
        position(head.x, head.y);
        wprintf(L"%lc", snake_head);    //打印蛇头
        for (int i = 0;i <= 2;i++)
        {
            position(body[i].x, body[i].y);
            wprintf(L"%lc", snake_body);    //打印蛇身
        }
    }
    else        //覆盖 
    {
        if (body[head.len - 1].x != 0)  //防止（0，0）位置的墙被覆盖，虽然不影响游戏
        {
            position(body[head.len - 1].x, body[head.len - 1].y);
            printf("  ");
        }
    }
}

void snakemove(int x, int y)    //移动蛇
{
    drawsnake(0);   //先覆盖
    flag[body[head.len - 1].x / 2][body[head.len - 1].y] = 0;
    flag[head.x / 2][head.y] = SnakeBody;
    for (int i = head.len - 1;i > 0;i--)
    {
        body[i].x = body[i - 1].x;
        body[i].y = body[i - 1].y;
    }
    body[0].x = head.x;
    body[0].y = head.y;
    head.x = head.x + x;
    head.y = head.y + y;
    drawsnake(1);   //打印蛇
}

void judge(int x, int y)    //判断
{
    eatfood(x, y);      //吃了食物
    if (bitself(x, y) == 1 || cantcrosswall(x, y) == 1)     //咬到自己或撞到墙，结束游戏
    {
        system("cls");
        exitWindow();   //结束页面
    }
}

void autorun(int x, int y)      //无操作时自动移动
{
    int cnt = 0;
    while (1)
    {
        if (cnt == 0)
        {
            cnt = sleeptime * 35;
        }
        while (--cnt)
        {
            if (_kbhit() != 0)      //有操作时退出循环
            {
                break;
            }
        }
        if (cnt == 0)   //如果无操作
        {
            snakemove(x, y);
            judge(x, y);
        }
        else    //有操作，退出这个函数
        {
            break;
        }
    }
}

void exitWindow(void)   //结束界面
{
    FILE* fp;
    int t;
    for (int i = 0;i < head.len;i++)
    {
        flag[body[i].x / 2][body[i].y] = 0;     //把上一局的蛇的标志清除
    }
    createborder();
    color(14);
    if (score > maxScore)
    {
        maxScore = score;
        t = fopen_s(&fp, "save.txt", "w");
        if (t == 0)
        {
            fseek(fp, 0, SEEK_SET);
            fprintf(fp, "%d", maxScore);
            fclose(fp);
        }
        position(56, 20);
        printf("创纪录啦！最高分被你刷新啦，真棒！！！");
    }
    else if (score == maxScore)
    {
        position(68, 20);
        printf("和记录持平！!");
    }
    else
    {
        int temp = maxScore - score;
        position(60, 20);
        printf("继续努力吧,你离最高分还差: %d分", temp);
    }
    //初始化一些变量
    sleeptime = 320;
    add = 2;
    score = 0;
    speed = 4;
    position(70, 23);
    color(15);
    printf("按1重新开始");
    position(69, 25);
    printf("按2返回主界面");
    position(69, 27);
    printf("按esc退出游戏");
    while (1)
    {
        int key = _getch();
        switch (key)
        {
        case '1':
            game();
        case '2':
            system("cls");
            welcometogame();
        case ESC:
            system("cls");
            exit(0);
        default:    //按其他键
            color(12);
            position(67, 30);
            printf("输入错误，重新选择");
        }
    }
}

void keyboardControl(void)      //键位控制
{
    int dir = UP;
    int temp = 0;
    while (1)
    {
        scoreandtips();
        switch (dir)
        {
        case UP:
            autorun(0, -1);
            temp = UP;
            break;
        case DOWN:
            autorun(0, 1);
            temp = DOWN;
            break;
        case RIGHT:
            autorun(2, 0);
            temp = RIGHT;
            break;
        case LEFT:
            autorun(-2, 0);
            temp = LEFT;
            break;
        }

        dir = _getch();     //键位输入
        switch (dir)
        {
            //按下的方向相同或相反，方向仍为原来的方向，即无反应
        case UP:
        case DOWN:
            if (temp != LEFT && temp != RIGHT)
            {
                dir = temp;
            }
            break;
        case LEFT:
        case RIGHT:
            if (temp != UP && temp != DOWN)
            {
                dir = temp;
            }
            break;
        case SpeedUp:   //按Q
            speedup();
            dir = temp;
            break;
        case SpeedDown: //按E
            speeddown();
            dir = temp;
            break;
        case ESC:   //退出
            system("cls");
            exitWindow();
        case SPACE:     //暂停
            color(14);
            position(100, 7);
            printf("游戏暂停");
            while (1)
            {
                if (_getch() == SPACE)  //再按一次空格，继续
                {
                    position(100, 7);
                    printf("        ");     //清除“游戏暂停”
                    break;
                }
                else if (_getch() == ESC)   //暂停时也可以退出
                {
                    system("cls");
                    exitWindow();
                }
            }
            dir = temp;
            break;
        default:    //按其他键无反应
            dir = temp;
            break;
        }
    }
}



