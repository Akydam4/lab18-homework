#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

typedef struct
{
	int number;
	char dep_place[50];
	int dep_h;
	int dep_m;
	char arr_place[50];
	int arr_h;
	int arr_m;
} Train;

int calc_duration(Train t)
{
	int dep_total = t.dep_h * 60 + t.dep_m;
	int arr_total = t.arr_h * 60 + t.arr_m;
	if (arr_total < dep_total)
	{
		arr_total += 24 * 60;
	}
	return arr_total - dep_total;
}

int main()
{
	setlocale(LC_ALL, "");

	Train trains[10];
	int n;
	printf("Введите количество поездов (5-10): ");
	scanf("%d", &n);
	if (n < 5 || n > 10)
	{
		printf("Некорректное количество записей\n");
		return 0;
	}

	for (int i = 0; i < n; i++)
	{
		printf("Поезд %d (номер, пункт отбытия, чч мм, пункт прибытия, чч мм): ", i + 1);
		scanf("%d %49s %d %d %49s %d %d",
			&trains[i].number,
			trains[i].dep_place, &trains[i].dep_h, &trains[i].dep_m,
			trains[i].arr_place, &trains[i].arr_h, &trains[i].arr_m);
	}

	printf("\nПоезда в пути более 7 часов 20 минут:\n");
	int found = 0;
	for (int i = 0; i < n; i++)
	{
		int dur = calc_duration(trains[i]);
		if (dur > 440)
		{
			printf("Поезд №%d: %s (%02d:%02d) -> %s (%02d:%02d), в пути %d ч. %d мин.\n",
				trains[i].number,
				trains[i].dep_place, trains[i].dep_h, trains[i].dep_m,
				trains[i].arr_place, trains[i].arr_h, trains[i].arr_m,
				dur / 60, dur % 60);
			found = 1;
		}
	}

	if (!found)
	{
		printf("Подходящих поездов не найдено\n");
	}

	return 0;
}
