#include <iostream>
#include <ctime>
using namespace std;

bool IsLeapYear(int year)
{
	return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int DaysInMonth(int month, int year)
{
	int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

	if (month == 2 && IsLeapYear(year))
	{
		return 29;
	}
	return days[month - 1];
}

bool IsCorrectDate(int day, int month, int year)
{
	if (year < 1 || month < 1 || month > 12)
	{
		return false;
	}
	return day >= 1 && day <= DaysInMonth(month, year);
}

int DaysFromStart(int day, int month, int year)
{
	int total = 0;

	for (int y = 1; y < year; y++)
	{
		if (IsLeapYear(y))
		{
			total += 366;
		}
		else
		{
			total += 365;
		}
	}

	for (int m = 1; m < month; m++)
	{
		total += DaysInMonth(m, year);
	}

	return total + day;
}

int DateDifference(int day1, int month1, int year1, int day2, int month2, int year2)
{
	int difference = DaysFromStart(day2, month2, year2) - DaysFromStart(day1, month1, year1);

	if (difference < 0)
	{
		difference = -difference;
	}
	return difference;
}

void FillArray(int arr[], int size)
{
	for (int i = 0; i < size; i++)
	{
		arr[i] = rand() % 21 - 10;
	}
}

void PrintArray(int arr[], int size)
{
	for (int i = 0; i < size; i++)
	{
		cout << arr[i] << " ";
	}
	cout << endl;
}

double Average(int arr[], int size)
{
	int sum = 0;

	for (int i = 0; i < size; i++)
	{
		sum += arr[i];
	}
	return (double)sum / size;
}

void CountElements(int arr[], int size, int& positive, int& negative, int& zero)
{
	positive = 0;
	negative = 0;
	zero = 0;

	for (int i = 0; i < size; i++)
	{
		if (arr[i] > 0)
		{
			positive++;
		}
		else if (arr[i] < 0)
		{
			negative++;
		}
		else
		{
			zero++;
		}
	}
}

int main()
{
	setlocale(LC_ALL, "ru");
	srand((unsigned)time(NULL));

	cout << "Задание 1" << endl;

	int day1, month1, year1, day2, month2, year2;

	cout << "Введите первую дату (день месяц год): ";
	cin >> day1 >> month1 >> year1;
	cout << "Введите вторую дату (день месяц год): ";
	cin >> day2 >> month2 >> year2;

	if (!IsCorrectDate(day1, month1, year1) || !IsCorrectDate(day2, month2, year2))
	{
		cout << "Неверная дата" << endl;
	}
	else
	{
		if (IsLeapYear(year1))
		{
			cout << year1 << " - високосный год" << endl;
		}
		else
		{
			cout << year1 << " - не високосный год" << endl;
		}

		if (IsLeapYear(year2))
		{
			cout << year2 << " - високосный год" << endl;
		}
		else
		{
			cout << year2 << " - не високосный год" << endl;
		}

		cout << "Разница между датами: " << DateDifference(day1, month1, year1, day2, month2, year2) << " дн." << endl;
	}

	cout << endl << "Задание 2 и 3" << endl;

	const int SIZE = 10;
	int arr[SIZE];

	FillArray(arr, SIZE);
	cout << "Массив: ";
	PrintArray(arr, SIZE);

	cout << "Среднее арифметическое: " << Average(arr, SIZE) << endl;

	int positive, negative, zero;
	CountElements(arr, SIZE, positive, negative, zero);

	cout << "Положительных: " << positive << endl;
	cout << "Отрицательных: " << negative << endl;
	cout << "Нулевых: " << zero << endl;

	return 0;
}
