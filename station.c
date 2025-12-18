#include "station.h"

// 在 station.c 中添加以下代码（定义全局变量）
int Site_Num1 = 0;                  // 定义并初始化站点数量
int Site_Num2 = 0;
struct Node *Head1 = NULL;          // 定义并初始化链表头指针（NULL表示空链表）
struct Node *Tail1 = NULL;          // 定义并初始化链表尾指针
struct Node *Head2 = NULL;
struct Node *Tail2 = NULL;

struct Node *Node_Init(struct Node *node)
{
    node->distance = 0;
    node->is_Interoperable = false;
    node->next = NULL;
    node->prev = NULL;

    return node;
}

bool Is_Same(char Curr_Name[], char Aim_Name[])
{
    int Length_Curr_Name = strlen(Curr_Name);
    int Length_Aim_Name = strlen(Aim_Name);

    if (Length_Curr_Name != Length_Aim_Name)
        return false;

    for (int i = 0; i < Length_Aim_Name; i++)
    {
        if (Curr_Name[i] != Aim_Name[i])
            return false;
    }
    return true;
}

void Add_Site_Front(struct Node **Head, struct Node **Tail, int Num)
{
    int Site_Num;
    if (Num == 1)
    {
        Site_Num1++;
        Site_Num = Site_Num1;
    }
    else
    {
        Site_Num2++;
        Site_Num = Site_Num2;
    }

    struct Node *Curr_Node = (struct Node *)malloc(sizeof(Node));
    Curr_Node = Node_Init(Curr_Node);

    printf("Please enter the site name and the distance to the next site\n\n\n");
    char Curr_Name[20];
    int Curr_Dis;

    scanf("%s", Curr_Name);
    scanf("%d", &Curr_Dis);

    strcpy(Curr_Node->name, Curr_Name);
    Curr_Node->distance = Curr_Dis;

    if (*Head == NULL)
    {
        *Head = Curr_Node;
    }
    else
    {
        Curr_Node->next = *Head;
        *Head = Curr_Node;
    }
    if (Site_Num == 1)
    {
        *Tail = *Head;
    }
    return;
}

void Add_Site_Middle(struct Node **Head, struct Node **Tail, int Num)
{
    if (*Head == NULL)
    {
        printf("The current station is empty. Please insert a new one first.\n\n\n");
        return;
    }

    int Site_Num;
    if (Num == 1)
    {
        Site_Num = Site_Num1;
    }
    else
    {
        Site_Num = Site_Num2;
    }

    struct Node *Curr_Node = (struct Node *)malloc(sizeof(Node));
    Curr_Node = Node_Init(Curr_Node);

    struct Node *Aim_Site;

    printf("Please enter the position where you want to insert (Before the nth station)(enter the number), new site name, distance to previous, distance to next:\n");
    int Aim_Pos;
    char Curr_Name[20];
    int Front_Dis, After_Dis;

    scanf("%d", &Aim_Pos);
    scanf("%s", Curr_Name);
    scanf("%d %d", &Front_Dis, &After_Dis);

    Aim_Site = *Head;
    int pos = 1;
    while (pos < Aim_Pos)
    {
        Aim_Site = Aim_Site->next;
        pos++;
        if (Aim_Site == NULL)
        {
            printf("Invalid position!\n");
            free(Curr_Node);
            return;
        }
    }

    strcpy(Curr_Node->name, Curr_Name);
    Curr_Node->distance = Front_Dis;

    if (Aim_Site->next == NULL)
    {
        Curr_Node->prev = Aim_Site;
        Curr_Node->next = NULL;
        Aim_Site->next = Curr_Node;
        *Tail = Curr_Node;
    }
    else
    {
        Curr_Node->next = Aim_Site->next;
        Aim_Site->next->prev = Curr_Node;
        Curr_Node->prev = Aim_Site;
        Aim_Site->next = Curr_Node;
        Curr_Node->next->distance = After_Dis;
    }
    if (Num == 1)
    {
        Site_Num1++;
    }
    else
    {
        Site_Num2++;
    }
    return;
}

void Add_Site_End(struct Node **Head, struct Node **Tail, int Num)
{
    if (Num == 1)
    {
        Site_Num1++;
    }
    else
    {
        Site_Num2++;
    }

    struct Node *Curr_Node = (struct Node *)malloc(sizeof(Node));
    Curr_Node = Node_Init(Curr_Node);
    printf("Please enter the station name and the distance from the previous station\n\n\n");
    char Curr_Name[20];
    scanf("%s", Curr_Name);
    int Front_Dis;
    scanf("%d", &Front_Dis);

    strcpy(Curr_Node->name, Curr_Name);
    Curr_Node->distance = Front_Dis;

    if (*Head == NULL)
    {
        *Head = Curr_Node;
        *Tail = Curr_Node;
        Curr_Node->prev = NULL;
        Curr_Node->next = NULL;
    }
    else
    {
        Curr_Node->prev = *Tail;
        (*Tail)->next = Curr_Node;
        Curr_Node->next = NULL;
        *Tail = Curr_Node;
    }
    return;
}

void Delete_Site(struct Node **Head, struct Node **Tail, int Num)
{
    if (*Head == NULL)
    {
        printf("No stations to delete! The list is empty.\n\n\n");
        return;
    }

    int Site_Num;
    if (Num == 1)
    {
        Site_Num = Site_Num1;
    }
    else
    {
        Site_Num = Site_Num2;
    }

    struct Node *Curr_Node;

    printf("Please enter the location of the station you want to delete.\n\n\n");
    int Aim_Pos;
    scanf("%d", &Aim_Pos);

    if (Aim_Pos < 1 || Aim_Pos > Site_Num)
    {
        printf("Sorry,Invalid Input. Current station count: %d\n\n\n", Site_Num);
        return;
    }

    Curr_Node = *Head;
    int pos = 1;
    while (pos < Aim_Pos)
    {
        Curr_Node = Curr_Node->next;
        pos++;
        if (Curr_Node == NULL)
        {
            printf("Position error!\n\n\n");
            return;
        }
    }

    if (Curr_Node->prev == NULL && Curr_Node->next == NULL)
    {
        *Head = NULL;
        *Tail = NULL;
    }
    else if (Curr_Node->prev == NULL)
    {
        *Head = Curr_Node->next;
        (*Head)->prev = NULL;
    }
    else if (Curr_Node->next == NULL)
    {
        *Tail = Curr_Node->prev;
        (*Tail)->next = NULL;
    }
    else
    {
        Curr_Node->next->distance += Curr_Node->distance;
        Curr_Node->prev->next = Curr_Node->next;
        Curr_Node->next->prev = Curr_Node->prev;
    }

    free(Curr_Node);

    if (Num == 1)
    {
        Site_Num1--;
    }
    else
    {
        Site_Num2--;
    }

    printf("Station at position %d deleted successfully!\n\n\n", Aim_Pos);
    return;
}

void Modify_Site(struct Node **Head, int Num)
{
    struct Node *Curr_Node;
    Curr_Node = *Head;

    int Site_Num;
    if (Num == 1)
    {
        Site_Num = Site_Num1;
    }
    else
    {
        Site_Num = Site_Num2;
    }

    printf("Please enter the location of the node you want to modify.\n\n\n");

    int Aim_Pos;
    scanf("%d", &Aim_Pos);

    if (Aim_Pos < 1 || Aim_Pos > Site_Num)
    {
        printf("Sorry,Invalid Input\n\n\n");
        return;
    }

    int Curr_Cnt = 1;

    while (Curr_Cnt != Aim_Pos)
    {
        Curr_Cnt++;
        Curr_Node = Curr_Node->next;
    }

    int flag;
    printf("What would you like to modify? Modify the site name (enter the number 1) \tModify the distance to the previous node (enter the number 2)\t Modify both the site name and the distance to the previous node (enter the number 3)\t\n\n\n");
    scanf("%d", &flag);
    if (flag == 1)
    {
        char New_Name[20];
        scanf("%s", New_Name);
        strcpy(Curr_Node->name, New_Name);
    }
    else if (flag == 2)
    {
        int Dis;
        scanf("%d", &Dis);
        Curr_Node->distance = Dis;
    }
    else if (flag == 3)
    {
        char New_Name[20];
        int Dis;
        scanf("%s", New_Name);
        scanf("%d", &Dis);
        strcpy(Curr_Node->name, New_Name);
        Curr_Node->distance = Dis;
    }
    else
    {
        printf("Sorry,Invalid Input\n\n\n");
        return;
    }
    return;
}

void Find_Same_Site()
{
    struct Node *Curr_Node1 = Head1;
    struct Node *Curr_Node2 = Head2;

    while (Curr_Node1 != NULL)
    {
        while (Curr_Node2 != NULL)
        {
            if (Is_Same(Curr_Node1->name, Curr_Node2->name))
            {
                Curr_Node1->is_Interoperable = true;
                Curr_Node2->is_Interoperable = true;
            }
            Curr_Node2 = Curr_Node2->next;
        }
        Curr_Node1 = Curr_Node1->next;
        Curr_Node2 = Head2;
    }
    return;
}

void Find_Way()
{
    Find_Same_Site();
    printf("Please enter the name of the starting station\n\n\n\n");
    char Start_Name[20];
    scanf("%s", Start_Name);
    printf("Please enter the name of the destination station\n\n\n\n");
    char End_Name[20];
    scanf("%s", End_Name);

    if (Is_Same(Start_Name, End_Name))
    {
        printf("Sorry, the starting station and destination station are the same.\n\n\n\n");
        return;
    }

    // 检查站点存在性
    bool start_in_line1 = false, start_in_line2 = false;
    bool end_in_line1 = false, end_in_line2 = false;

    struct Node *curr = Head1;
    while (curr != NULL)
    {
        if (Is_Same(curr->name, Start_Name))
            start_in_line1 = true;
        if (Is_Same(curr->name, End_Name))
            end_in_line1 = true;
        curr = curr->next;
    }

    curr = Head2;
    while (curr != NULL)
    {
        if (Is_Same(curr->name, Start_Name))
            start_in_line2 = true;
        if (Is_Same(curr->name, End_Name))
            end_in_line2 = true;
        curr = curr->next;
    }

    if (!start_in_line1 && !start_in_line2)
    {
        printf("Start station not found in any line!\n\n\n");
        return;
    }

    if (!end_in_line1 && !end_in_line2)
    {
        printf("End station not found in any line!\n\n\n");
        return;
    }

    // 情况1: 起点和终点在同一线路
    if ((start_in_line1 && end_in_line1) || (start_in_line2 && end_in_line2))
    {
        struct Node *line = start_in_line1 ? Head1 : Head2;
        bool isForward = true;

        // 检查方向
        struct Node *start_node = line;
        while (start_node != NULL && !Is_Same(start_node->name, Start_Name))
            start_node = start_node->next;

        struct Node *end_node = start_node;
        while (end_node != NULL && !Is_Same(end_node->name, End_Name))
            end_node = end_node->next;

        if (end_node == NULL)
        {
            // 需要反向查找
            isForward = false;
        }

        Print(line, Start_Name, End_Name, isForward);
        return;
    }

    // 情况2: 需要换乘
    printf("Looking for transfer route...\n\n\n");

    // 找到所有可换乘的站点
    struct Node *transfer_stations[20];
    int transfer_count = 0;

    curr = Head1;
    while (curr != NULL)
    {
        if (curr->is_Interoperable)
        {
            transfer_stations[transfer_count++] = curr;
        }
        curr = curr->next;
    }

    // 为每个换乘点计算路径
    int min_distance = INT_MAX;
    int best_transfer = -1;
    bool best_direction1 = true, best_direction2 = true;

    for (int i = 0; i < transfer_count; i++)
    {
        struct Node *transfer = transfer_stations[i];

        // 计算线路1上的路径（起点到换乘点）
        int dist1 = 0;
        bool dir1 = true;
        struct Node *node1 = Head1;

        // 找到起点在线路1中的位置
        while (node1 != NULL && !Is_Same(node1->name, Start_Name))
            node1 = node1->next;

        if (node1 != NULL)
        {
            // 检查从起点到换乘点的方向
            struct Node *temp = node1;
            while (temp != NULL && !Is_Same(temp->name, transfer->name))
            {
                if (temp->next != NULL)
                    dist1 += temp->distance;
                temp = temp->next;
            }

            if (temp == NULL)
            {
                // 需要反向
                dir1 = false;
                dist1 = 0;
                temp = node1;
                while (temp != NULL && !Is_Same(temp->name, transfer->name))
                {
                    if (temp->prev != NULL)
                        dist1 += temp->prev->distance;
                    temp = temp->prev;
                }
            }
        }

        // 计算线路2上的路径（换乘点到终点）
        int dist2 = 0;
        bool dir2 = true;
        struct Node *node2 = Head2;

        // 找到换乘点在线路2中的位置
        while (node2 != NULL && !Is_Same(node2->name, transfer->name))
            node2 = node2->next;

        if (node2 != NULL)
        {
            // 检查从换乘点到终点的方向
            struct Node *temp = node2;
            while (temp != NULL && !Is_Same(temp->name, End_Name))
            {
                if (temp->next != NULL)
                    dist2 += temp->distance;
                temp = temp->next;
            }

            if (temp == NULL)
            {
                // 需要反向
                dir2 = false;
                dist2 = 0;
                temp = node2;
                while (temp != NULL && !Is_Same(temp->name, End_Name))
                {
                    if (temp->prev != NULL)
                        dist2 += temp->prev->distance;
                    temp = temp->prev;
                }
            }
        }

        int total_dist = dist1 + dist2;
        if (total_dist < min_distance && total_dist > 0)
        {
            min_distance = total_dist;
            best_transfer = i;
            best_direction1 = dir1;
            best_direction2 = dir2;
        }
    }

    if (best_transfer != -1)
    {
        printf("Best route found via transfer station:\n\n\n");
        struct Node *best_transfer_node = transfer_stations[best_transfer];

        printf("Line 1: ");
        Print(Head1, Start_Name, best_transfer_node->name, best_direction1);

        printf("Transfer at: %s\n", best_transfer_node->name);

        printf("Line 2: ");
        Print(Head2, best_transfer_node->name, End_Name, best_direction2);

        printf("Total distance: %d\n", min_distance);
    }
    else
    {
        printf("No valid route found between the stations.\n\n\n");
    }
}

void Print(struct Node *Head, char Start_Name[], char End_Name[], bool isForward)
{
    struct Node *Curr_Node = Head;
    int total_distance = 0;
    bool found_start = false;

    // 找到起点
    while (Curr_Node != NULL && !Is_Same(Curr_Node->name, Start_Name))
    {
        Curr_Node = Curr_Node->next;
    }

    if (Curr_Node == NULL)
    {
        printf("Start station not found!\n\n\n");
        return;
    }

    printf("Route: ");

    if (isForward)
    {
        // 正向打印：从起点到终点
        while (Curr_Node != NULL)
        {
            printf("%s", Curr_Node->name);
            if (Curr_Node->next != NULL && !Is_Same(Curr_Node->name, End_Name))
            {
                total_distance += Curr_Node->distance;
                printf(" -> ");
            }

            if (Is_Same(Curr_Node->name, End_Name))
                break;

            Curr_Node = Curr_Node->next;
        }
    }
    else
    {
        // 反向打印：从终点到起点
        while (Curr_Node != NULL)
        {
            printf("%s", Curr_Node->name);
            if (Curr_Node->prev != NULL && !Is_Same(Curr_Node->name, End_Name))
            {
                total_distance += Curr_Node->prev->distance;
                printf(" -> ");
            }

            if (Is_Same(Curr_Node->name, End_Name))
                break;

            Curr_Node = Curr_Node->prev;
        }
    }

    printf("\nTotal distance: %d\n\n", total_distance);
}

void Build_Way(struct Node **Head, struct Node **Tail, int Num)
{
    while (1)
    {
        printf("Please select your next action\n\n");

        printf("\n1 : Add Site\n2 : Delete Site\n3 : Modify Site\n4 : Exit\n");
        int flag;
        while (1)
        {
            scanf("%d", &flag);
            if (flag != 1 && flag != 2 && flag != 3 && flag != 4 && flag != 5)
            {
                printf("Invalid input.Please try again.\n");
            }
            else
                break;
        }
        if (flag == 1)
        {
            int order;
            printf("Do you want to insert a site at the front(please enter number 1), in the middle(please enter number 2), or at the end(please enter number 3)?\n\n\n");
            scanf("%d", &order);
            if (order == 1)
            {
                Add_Site_Front(Head, Tail, Num);
            }
            else if (order == 2)
            {
                Add_Site_Middle(Head, Tail, Num);
            }
            else if (order == 3)
            {
                Add_Site_End(Head, Tail, Num);
            }
        }
        else if (flag == 2)
        {
            Delete_Site(Head, Tail, Num);
        }
        else if (flag == 3)
        {
            Modify_Site(Head, Num);
        }
        else if (flag == 4)
        {
            break;
        }
        else
        {
            printf("Invalid input. Please re-enter.\n\n\n");
        }
    }
    // Print(Head);
    return;
}