#include <stdlib.h>
#include <stdio.h>
#include "stringfunc.h"

//Подсчет частоты символов
void task1(void)
{
    unsigned int *freq;
    freq = malloc(0x110000 * sizeof(unsigned int));
    if (freq == NULL)
    {
        fprintf(stderr, "Ошибка выделения памяти\n");
        return;
    }

    for ( int i = 0; i < 0x110000; i++)
    {
        freq[i] = 0;
    }

    int next = -1;
    int c;
    unsigned int x;
    int n;
    unsigned int code;
    while (1)
    {
        if (next != -1)
        {
            c = next;
            next = -1;
        }

        else
        {
            c = getchar();
        }

        if (c == EOF)
        {
            break;
        }
        
        x = (unsigned char)c;
        n = 0;

        if ((x & 0x80) == 0)
        {
            freq[x]++;
        }

        else
        {
            if ((x & 0xE0) == 0xC0)
            {
                n = 2;
            }

            else if ((x & 0xF0) == 0xE0)
            {
                n = 3;
            }

            else if ((x & 0xF8) == 0XF0 && x <= 0xF4)
            {
                n = 4;
            }
            else
            {
                continue;
            }
            
        }

        if (n == 2)
        {
            code = x & 0x1F;
            c = getchar();
            if (c == EOF)
            {
                break;
            }
            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
                continue;
            }
            
            code = (code << 6) | (x & 0x3F);
        }
        else if (n == 3)
        {
            code = x & 0x0F;
            c = getchar();
            if (c == EOF)
            {
                break;
            }

            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
                continue;
            }

            if ((code == 0 && x < 0xA0) || (code == 0x0D && x > 0x9F))
            {
                continue;
            }
            
            code = (code << 6) | (x & 0x3F);
            c = getchar();
            if (c == EOF)
            {
                break;
            }

            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
                continue;
            }
            code = (code << 6) | (x & 0x3F);
        }

        else if (n == 4)
        {
            code = x & 0x07;
            c = getchar();
            if (c == EOF)
            {
                break;
            }
            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
                continue;
            }
            if ((code == 0 && x < 0x90) || (code == 4 && x > 0x8F))
            {
                continue;
            }
            
            code = (code << 6) | (x & 0x3F);

            c = getchar();
            if (c == EOF)
            {
                break;
            }
            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
               continue;
            }
            code = (code << 6) | (x & 0x3F);

            c = getchar();
            if (c == EOF)
            {
                break;
            }
            x = (unsigned char)c;
            if ((x & 0xC0) != 0x80)
            {
                next = c;
                continue;
            }
            code = (code << 6) | (x & 0x3F);
        }
        if (n != 0)
        {
            freq[code]++;
        }
    }
    for ( unsigned int i = 0; i < 0x110000; i++)
    {
        if (freq[i] != 0)
        {
            if (i == '\n')
            {
                printf("\\n\t%u\n", freq[i]);
            }
            else if (i == '\t')
            {
                printf("\\t\t%u\n", freq[i]);
            }
            else if (i == '\r')
            {
                printf("\\r\t%u\n", freq[i]);
            }
            else
            {
                if (i <= 0x7F)
            {
                putchar(i);
            }
            else if (i <= 0x7FF)
            {
                putchar(0xC0 | (i >> 6));
                putchar(0x80 | (i & 0x3F));
            }
            else if (i <= 0xFFFF)   
            {
                putchar(0xE0 | (i >> 12));
                putchar(0x80 | ((i >> 6) & 0x3F));
                putchar(0x80 | (i & 0x3F));
            }
            else
            {
                putchar(0xF0 | (i >> 18));
                putchar(0x80 | ((i >> 12) & 0x3F));
                putchar(0x80 | ((i >> 6) & 0x3F));
                putchar(0x80 | (i & 0x3F));
            }
                printf("\t%u\n", freq[i]);
            }
            
         }
        
    }
    free(freq);
}

//средняя длина базового слова
void task21(void)
{
    unsigned int word_leng = 0;
    unsigned int total_leng = 0;
    unsigned int count_word = 0;
    int next = -1;
    int c;
    unsigned int x;
    int n;
    unsigned int code;
    while (1)
    {
        if (next != -1)
        {
            c = next;
            next = -1;
        }

        else
        {
            c = getchar();
        }

        if (c == EOF)
        {
            break;
        }
        x = (unsigned char)c;
        n = 0;
        if ((x & 0x80) == 0)
        {
            n = 1;
        }
        else if ((x & 0xE0) == 0xC0)
        {
            n = 2;
        }

        else if ((x & 0xF0) == 0xE0)
        {
            n = 3;
        }

        else if ((x & 0xF8) == 0XF0 && x <= 0xF4)
        {
            n = 4;
        }
        
        if (n == 1)
        {
            code = x;
        }
        else if (n == 2)
        {
            code = x & 0x1F;
        }
        else if (n == 3)
        {
            code = x & 0x0F;
        }
        else if (n == 4)
        {
            code = x & 0x07;
        }
        for (int j = 1; j < n; j++)
        {
            c = getchar();

        if (c == EOF)
        {
            n = 0;
            break;
        }
            x = (unsigned char)c;

        if ((x & 0xC0) != 0x80)
        {
            n = 0;
            next = c;
            break;
        }
            code = (code << 6) | (x & 0x3F);
        }
        if (n == 0)
        {
            continue;
        }

        if (code >= 0x30 && code <= 0x39)
        {
            word_leng++;
        }
        else if ((code >= 0x41 && code <= 0x5A) || (code >= 0x61 && code <= 0x7A))
        {
            word_leng++;
        }
        else if ((code >= 0x0410 && code <= 0x044F) || code == 0x0401 || code == 0x0451)
        {
            word_leng++;
        }
        else
        {
            if (word_leng > 0)
            {
                total_leng += word_leng;
                count_word++;
                word_leng = 0;
            }
        }
    }
    if (word_leng > 0)
    {
        total_leng += word_leng;
        count_word++;
    }

    if (count_word == 0)
    {
        printf("0.000\n");
    }
    else
    {
        printf("%.3f\n", (double)total_leng / count_word);
    }
}

void task34(void)
{
    unsigned int punctuation_count = 0;
    int next = -1;
    int c;
    unsigned int x;
    int n;
    unsigned int code;
        while (1)
    {
        if (next != -1)
        {
            c = next;
            next = -1;
        }

        else
        {
            c = getchar();
        }

        if (c == EOF)
        {
            break;
        }
        x = (unsigned char)c;
        n = 0;

        if ((x & 0x80) == 0)
        {
            n = 1;
        }
        else if ((x & 0xE0) == 0xC0)
        {
            n = 2;
        }
        else if ((x & 0xF0) == 0xE0)
        {
            n = 3;
        }
        else if ((x & 0xF8) == 0xF0 && x <= 0xF4)
        {
            n = 4;
        }
        if (n == 0)
        {
            continue;
        }

        if (n == 1)
        {
            code = x;
        }
        else if (n == 2)
        {
            code = x & 0x1F;
        }
        else if (n == 3)
        {
            code = x & 0x0F;
        }
        else if (n == 4)
        {
            code = x & 0x07;
        }
        
        for (int j = 1; j < n; j++)
        {
        c = getchar();

        if (c == EOF)
        {
            n = 0;
            break;
        }

        x = (unsigned char)c;

        if ((x & 0xC0) != 0x80)
        {
            n = 0;
            next = c;
            break;
        }

        code = (code << 6) | (x & 0x3F);
        }

        if (n == 0)
        {
            continue;
        }

        if (code >= 0x30 && code <= 0x39)
        {
            continue;
        }
        
        if ((code >= 0x41 && code <= 0x5A) || (code >= 0x61 && code <= 0x7A))
        {
            continue;
        }
        
        if ((code >= 0x0410 && code <= 0x044F) || code == 0x0401 || code == 0x0451)
        {
            continue;
        }
        
        if (code == 0x20 || code == 0x09 || code == 0x0A || code == 0x0D)
        {
            continue;
        }
        punctuation_count++;
    }
    printf("%u\n", punctuation_count);
}

void task47(int shift)
{
    unsigned int upper[33] = {
        0x0410, 0x0411, 0x0412, 0x0413, 0x0414,
        0x0415, 0x0401, 0x0416, 0x0417, 0x0418,
        0x0419, 0x041A, 0x041B, 0x041C, 0x041D,
        0x041E, 0x041F, 0x0420, 0x0421, 0x0422,
        0x0423, 0x0424, 0x0425, 0x0426, 0x0427,
        0x0428, 0x0429, 0x042A, 0x042B, 0x042C,
        0x042D, 0x042E, 0x042F
    };

    unsigned int lower[33] = {
        0x0430, 0x0431, 0x0432, 0x0433, 0x0434,
        0x0435, 0x0451, 0x0436, 0x0437, 0x0438,
        0x0439, 0x043A, 0x043B, 0x043C, 0x043D,
        0x043E, 0x043F, 0x0440, 0x0441, 0x0442,
        0x0443, 0x0444, 0x0445, 0x0446, 0x0447,
        0x0448, 0x0449, 0x044A, 0x044B, 0x044C,
        0x044D, 0x044E, 0x044F
    };

    int shift26 = shift % 26;
    int shift33 = shift % 33;

    if (shift26 < 0)
        shift26 += 26;

    if (shift33 < 0)
        shift33 += 33;

    int c;
    int next = -1;

    while (1)
    {
        if (next != -1)
        {
            c = next;
            next = -1;
        }
        else
        {
            c = getchar();
        }

        if (c == EOF)
            break;

        unsigned char bytes[4];
        unsigned int x = (unsigned char)c;
        unsigned int code;
        int n;
        int used = 1;

        bytes[0] = (unsigned char)x;

        if (x < 0x80)
        {
            code = x;
            n = 1;
        }
        else if ((x & 0xE0) == 0xC0)
        {
            code = x & 0x1F;
            n = 2;
        }
        else if ((x & 0xF0) == 0xE0)
        {
            code = x & 0x0F;
            n = 3;
        }
        else if ((x & 0xF8) == 0xF0)
        {
            code = x & 0x07;
            n = 4;
        }
        else
        {
            putchar(c);
            continue;
        }

        int valid = 1;

        for (int j = 1; j < n; j++)
        {
            c = getchar();

            if (c == EOF)
            {
                valid = 0;
                break;
            }

            x = (unsigned char)c;

            if ((x & 0xC0) != 0x80)
            {
                next = c;
                valid = 0;
                break;
            }

            bytes[used++] = (unsigned char)x;
            code = (code << 6) | (x & 0x3F);
        }

        if (!valid)
        {
            for (int j = 0; j < used; j++)
                putchar(bytes[j]);

            if (c == EOF)
                break;

            continue;
        }

        if (code >= 'A' && code <= 'Z')
        {
            code = 'A' + (code - 'A' + shift26) % 26;
        }
        else if (code >= 'a' && code <= 'z')
        {
            code = 'a' + (code - 'a' + shift26) % 26;
        }
        else
        {
            for (int j = 0; j < 33; j++)
            {
                if (code == upper[j])
                {
                    code = upper[(j + shift33) % 33];
                    break;
                }

                if (code == lower[j])
                {
                    code = lower[(j + shift33) % 33];
                    break;
                }
            }
        }

        if (code < 0x80)
        {
            putchar(code);
        }
        else if (code < 0x800)
        {
            putchar(0xC0 | (code >> 6));
            putchar(0x80 | (code & 0x3F));
        }
        else if (code < 0x10000)
        {
            putchar(0xE0 | (code >> 12));
            putchar(0x80 | ((code >> 6) & 0x3F));
            putchar(0x80 | (code & 0x3F));
        }
        else
        {
            putchar(0xF0 | (code >> 18));
            putchar(0x80 | ((code >> 12) & 0x3F));
            putchar(0x80 | ((code >> 6) & 0x3F));
            putchar(0x80 | (code & 0x3F));
        }
    }
}
