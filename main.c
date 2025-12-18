#include "station.h"
#include "linearlist.h"

int main()
{
    Head1 = NULL, Tail1 = NULL;
    Head2 = NULL, Tail2 = NULL;

    printf("Welcome!\n");
    int Choose;
    while (1)
    {
        printf("Do you want to build the first line (enter 1), the second line (enter 2), exit the system (enter 3), or find a related route (enter 4)?");
        scanf("%d", &Choose);
        if (Choose == 1)
        {
            Build_Way(&Head1, &Tail1, Choose);
        }
        else if (Choose == 2)
        {
            Build_Way(&Head2, &Tail2, Choose);
        }
        else if (Choose == 3)
        {
            break;
        }
        else if (Choose == 4)
        {
            Find_Way();
        }
        else
        {
            printf("Invalid input! Please re-enter!");
        }
    }

    //线性表部分

    init();

    operate();

    printf("Thank you for using our service\n");
    return 0;
}
