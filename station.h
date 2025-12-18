//
// Created by zxt on 2025/10/14.
//

#ifndef STATION_H
#define STATION_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

// 正确示例：在头文件中用 extern 声明全局变量
extern int Site_Num1;  // 声明：仅告诉编译器存在该变量
extern int Site_Num2;
extern struct Node *Head1, *Tail1;
extern struct Node *Head2, *Tail2;

typedef struct Node
{
    char name[20];
    int distance;
    struct Node *prev, *next;
    bool is_Interoperable;

} Node;

//struct Node *Head1, *Tail1;
//struct Node *Head2, *Tail2;

void Add_Site_Front(struct Node **Head, struct Node **Tail, int Num);              // 实现前插
void Add_Site_Middle(struct Node **Head, struct Node **Tail, int Num);             // 实现在中间某一个站点前面插入
void Add_Site_End(struct Node **Head, struct Node **Tail, int Num);                // 实现后插
void Delete_Site(struct Node **Head, struct Node **Tail, int Num);                 // 删除一个节点
void Modify_Site(struct Node **Head, int Num);                                     // 修改节点信息
void Find_Same_Site();                                                             // 查找两条线路中相交的节点
struct Node *Node_Init(struct Node *node);                                         // 初始化节点
bool Is_Same(char Curr_Name[], char Aim_Name[]);                                   // 判断名字是否相同
void Print(struct Node *Head, char Start_Name[], char End_Name[], bool isForward); // 打印相关路径
void Build_Way(struct Node **Head, struct Node **Tail, int Num);
void Find_Way();                                                                   // 查找线路

// 初始化建立线路
#endif //BUS_ROUTE__MANAGEMENT_STATION_H