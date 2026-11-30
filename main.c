//ENCODING: UTF-8
#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Используйте: ./main <маршрут> [парамерт]\n");
        return 2;
    }

    if (argv[1][0] == '1' && argv[1][1] == '\0')
    {
        task1();
    }
    else if (argv[1][0] == '2' && argv[1][1] == '/' && argv[1][2] == '1' && argv[1][3] == '\0')
    {
        task21();
    }
    else if (argv[1][0] == '3' && argv[1][1] == '/' && argv[1][2] == '4' && argv[1][3] == '\0')
    {
    task34();
    }
    else if (argv[1][0] == '4' && argv[1][1] == '/' &&
         argv[1][2] == '7' && argv[1][3] == '\0')
{
    if (argc != 3)
    {
        fprintf(stderr, "Укажите величину сдвига\n");
        return 2;
    }

    int shift = 0;
    int sign = 1;
    int i = 0;

    if (argv[2][0] == '-')
    {
        sign = -1;
        i++;
    }
    else if (argv[2][0] == '+')
    {
        i++;
    }

    if (argv[2][i] == '\0')
    {
        fprintf(stderr, "Неверный параметр\n");
        return 2;
    }

    while (argv[2][i] != '\0')
    {
        if (argv[2][i] < '0' || argv[2][i] > '9')
        {
            fprintf(stderr, "Неверный параметр\n");
            return 2;
        }

        shift = shift * 10 + (argv[2][i] - '0');
        i++;
    }

    task47(shift * sign);
}
    

    return 0;
}
