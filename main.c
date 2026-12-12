#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <string.h>

typedef struct
{
	float x;
	float y;
	char name;
} Point;

typedef struct
{
	char title[50];
	int year;
	double price;
} Book;

void put_point(Point z)
{
	printf("point %c (%.2f, %.2f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
	return (float)sqrt((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point midpoint(Point z, Point w)
{
	Point m;
	m.x = (z.x + w.x) / 2.0f;
	m.y = (z.y + w.y) / 2.0f;
	m.name = 'M';
	return m;
}

int quadrant(Point z)
{
	if (z.x > 0 && z.y > 0)
	{
		return 1;
	}
	if (z.x < 0 && z.y > 0)
	{
		return 2;
	}
	if (z.x < 0 && z.y < 0)
	{
		return 3;
	}
	if (z.x > 0 && z.y < 0)
	{
		return 4;
	}
	return 0;
}

void print_centered(const char *text)
{
	int len = (int)strlen(text);
	int pad = (80 - len) / 2;
	if (pad < 0)
	{
		pad = 0;
	}
	for (int i = 0; i < pad; i++)
	{
		putchar('*');
	}
	printf("%s", text);
	for (int i = pad + len; i < 80; i++)
	{
		putchar('*');
	}
	putchar('\n');
}

int main()
{
	setlocale(LC_ALL, "");

	Point a, b;
	printf("Введите имя и координаты первой точки (x y): ");
	scanf(" %c %f %f", &a.name, &a.x, &a.y);
	printf("Введите имя и координаты второй точки (x y): ");
	scanf(" %c %f %f", &b.name, &b.x, &b.y);

	put_point(a);
	put_point(b);
	printf("Расстояние: %.2f\n", dist(a, b));
	Point mid = midpoint(a, b);
	printf("Середина отрезка: ");
	put_point(mid);
	printf("Четверть точки %c: %d\n", a.name, quadrant(a));

	time_t t = time(NULL);
	struct tm *mytime = localtime(&t);
	const char *days[7] = { "воскресенье", "понедельник", "вторник", "среда", "четверг", "пятница", "суббота" };
	char buf[128];

	sprintf(buf, "Московское время %02d:%02d:%02d", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
	print_centered(buf);

	sprintf(buf, "%s, %02d.%02d.%d", days[mytime->tm_wday], mytime->tm_mday, mytime->tm_mon + 1, mytime->tm_year + 1900);
	print_centered(buf);

	sprintf(buf, "сегодня %d-й день %d года", mytime->tm_yday + 1, mytime->tm_year + 1900);
	print_centered(buf);

	Book bk;
	printf("Введите название книги, год и цену: ");
	scanf("%49s %d %lf", bk.title, &bk.year, &bk.price);
	printf("Книга: %s, год: %d, цена: %.2lf\n", bk.title, bk.year, bk.price);

	return 0;
}
