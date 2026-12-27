#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define PARA 95
#define SHIR 80
#define RAMKA 10

struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

void put_point(Point z);
float dist(Point z, Point w);
Point seredina(Point z, Point w);
int chetvert(Point z);
int func_dni(int mon, int god);
char* func_soob(struct tm t, int nom, int para1, int para, char* s);
char* func_okno(char* s, char* okno);

int main()
{
    setlocale(LC_ALL, "Rus");
    setlocale(LC_NUMERIC, "C");
    Point a, b, c;
    int i, k, ch, min, para1, para;
    char s[SHIR + 1], okno[SHIR + 1];
    struct tm* mytime;
    time_t t;

    printf("Задание 1\n");
    a.name = 'A';
    b.name = 'B';
    printf("Введите координаты точки A: ");
    scanf("%f%f", &a.x, &a.y);
    printf("Введите координаты точки B: ");
    scanf("%f%f", &b.x, &b.y);
    put_point(a);
    put_point(b);
    printf("Расстояние AB = %.2f\n", dist(a, b));
    c = seredina(a, b);
    printf("Середина отрезка: ");
    put_point(c);
    k = chetvert(c);
    if (k == 0) printf("Точка C лежит на оси\n");
    else printf("Точка C в %d четверти\n", k);

    printf("\nЗадание 2\n");
    printf("Начало первой пары (часы минуты): ");
    scanf("%d%d", &ch, &min);
    para1 = ch * 60 + min;
    printf("Начало текущей пары (часы минуты): ");
    scanf("%d%d", &ch, &min);
    para = ch * 60 + min;

    t = time(NULL);
    mytime = localtime(&t);
    printf("Московское время %02d:%02d:%02d\n\n", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    for (i = 0; i < SHIR; i++)
        printf("*");
    printf("\n");
    for (i = 1; i <= 12; i++)
    {
        func_soob(*mytime, i, para1, para, s);
        printf("%s\n", func_okno(s, okno));
    }
    for (i = 0; i < SHIR; i++)
        printf("*");
    printf("\n");

    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    float dx, dy;
    dx = z.x - w.x;
    dy = z.y - w.y;
    return (float)sqrt(dx * dx + dy * dy);
}

Point seredina(Point z, Point w)
{
    Point c;
    c.name = 'C';
    c.x = (z.x + w.x) / 2;
    c.y = (z.y + w.y) / 2;
    return c;
}

int chetvert(Point z)
{
    int k = 0;
    if (z.x > 0 && z.y > 0) k = 1;
    else if (z.x < 0 && z.y > 0) k = 2;
    else if (z.x < 0 && z.y < 0) k = 3;
    else if (z.x > 0 && z.y < 0) k = 4;
    return k;
}

int func_dni(int mon, int god)
{
    int dni[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int k = dni[mon];
    if (mon == 1 && (god % 4 == 0 && god % 100 != 0 || god % 400 == 0))
        k = 29;
    return k;
}

char* func_soob(struct tm t, int nom, int para1, int para, char* s)
{
    char* den[7] = { "воскресенье", "понедельник", "вторник", "среда", "четверг", "пятница", "суббота" };
    char* mes[12] = { "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря" };
    char* rim[12] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII" };
    char* sezon[4] = { "зима", "весна", "лето", "осень" };
    char* sezona[4] = { "зимы", "весны", "лета", "осени" };
    int god = t.tm_year + 1900;
    int dni = func_dni(t.tm_mon, god);
    int sek = t.tm_hour * 3600 + t.tm_min * 60 + t.tm_sec;
    int sez = (t.tm_mon + 1) % 12 / 3;
    int i, k;

    switch (nom)
    {
    case 1: sprintf(s, "%s", den[t.tm_wday]); break;
    case 2: sprintf(s, "%02d.%02d.%d", t.tm_mday, t.tm_mon + 1, god); break;
    case 3: sprintf(s, "%d %s", t.tm_mday, mes[t.tm_mon]); break;
    case 4: sprintf(s, "сегодня %d-й день %d года", t.tm_yday + 1, god); break;
    case 5:
        k = (7 - t.tm_wday) * 24 * 3600 - sek;
        if (t.tm_wday == 0) sprintf(s, "сегодня воскресенье");
        else sprintf(s, "до воскресенья %d дней и %d часов", k / 3600 / 24, k / 3600 % 24);
        break;
    case 6:
        k = sek / 60 - para1;
        if (k < 0) sprintf(s, "первая пара еще не началась");
        else sprintf(s, "с первой пары прошло %d часов %d минут", k / 60, k % 60);
        break;
    case 7: sprintf(s, "до Нового года осталось %d месяцев и %d дней", 11 - t.tm_mon, dni - t.tm_mday + 1); break;
    case 8:
        k = (para + PARA) * 60 - sek;
        if (k < 0 || k > PARA * 60) sprintf(s, "сейчас пара не идет");
        else sprintf(s, "до конца пары %d минут и %d секунд", k / 60, k % 60);
        break;
    case 9: sprintf(s, "до конца месяца %d дней, до конца года %d месяцев", dni - t.tm_mday, 11 - t.tm_mon); break;
    case 10: sprintf(s, "%s %d", rim[t.tm_mon], god); break;
    case 11: sprintf(s, "%s %02d", sezon[sez], god % 100); break;
    case 12:
        k = t.tm_mday;
        for (i = 1; i <= (t.tm_mon + 1) % 3; i++)
            k += func_dni((t.tm_mon - i + 12) % 12, god);
        sprintf(s, "идет %d день %s", k, sezona[sez]);
        break;
    }
    return s;
}

char* func_okno(char* s, char* okno)
{
    int i, n = strlen(s), begin = (SHIR - n) / 2;
    for (i = 0; i < SHIR; i++)
        if (i < RAMKA || i >= SHIR - RAMKA) okno[i] = '*';
        else if (i >= begin && i < begin + n) okno[i] = s[i - begin];
        else okno[i] = ' ';
    okno[SHIR] = '\0';
    return okno;
}
