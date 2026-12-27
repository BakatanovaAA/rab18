// Вариант 2. Запись "Поезд": № поезда, пункт и время прибытия, пункт и время отбытия.
// Ввести 5-10 записей. Вывести все сведения о поездах, время пребывания в пути
// которых превышает 7 часов 20 минут.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define N 10
#define PUT 440

typedef struct {
    int nomer;
    char otkuda[30];
    int ch_otb, min_otb;
    char kuda[30];
    int ch_prib, min_prib;
} Poezd;

int func_put(Poezd p);

int main()
{
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Rus");
    Poezd p[N];
    int n, i, put, kol = 0;

    printf("Сколько поездов (от 5 до %d): ", N);
    scanf("%d", &n);
    if (n < 5 || n > N)
    {
        printf("Ошибка: от 5 до %d\n", N);
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nПоезд %d\n", i + 1);
        printf("Номер поезда: ");
        scanf("%d", &p[i].nomer);
        printf("Пункт отбытия: ");
        scanf("%29s", p[i].otkuda);
        printf("Время отбытия (часы минуты): ");
        scanf("%d%d", &p[i].ch_otb, &p[i].min_otb);
        printf("Пункт прибытия: ");
        scanf("%29s", p[i].kuda);
        printf("Время прибытия (часы минуты): ");
        scanf("%d%d", &p[i].ch_prib, &p[i].min_prib);
    }

    printf("\nПоезда, которые в пути больше 7 часов 20 минут:\n");
    for (i = 0; i < n; i++)
    {
        put = func_put(p[i]);
        if (put > PUT)
        {
            printf("№%d: %s %02d:%02d - %s %02d:%02d, в пути %d ч %d мин\n",
                p[i].nomer, p[i].otkuda, p[i].ch_otb, p[i].min_otb,
                p[i].kuda, p[i].ch_prib, p[i].min_prib, put / 60, put % 60);
            kol++;
        }
    }
    if (kol == 0) printf("таких поездов нет\n");

    return 0;
}

int func_put(Poezd p)
{
    int put;
    put = (p.ch_prib * 60 + p.min_prib) - (p.ch_otb * 60 + p.min_otb);
    if (put < 0) put += 24 * 60;
    return put;
}
