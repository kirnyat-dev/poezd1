#include <iostream>
#include <windows.h>
#include <ctime>

const int vagons = 18;																
const int seats = 36;

void YesFillTrain(int train[vagons][seats])
{
	for (int i = 0; i < vagons; i++)
	{
		for (int j = 0; j < seats; j++)
		{
			train[i][j] = rand() % 2;
		}
	}
}
void NoFillTrain(int train[vagons][seats])
{
	for (int i = 0; i < vagons; i++)
	{
		for (int j = 0; j < seats; j++)
		{
			train[i][j] = 0;
		}
	}
}
void ShowTrain(int train[vagons][seats])
{
	for (int i = 0; i < vagons; i++)
	{
		for (int j = 0; j < seats; j++)
		{
			std::cout << train[i][j] << " ";
		}
		std::cout << "\n";
	}
}

void reserveSeat(int train[vagons][seats], int vagon, int seat)
{
	if (train[vagon][seat] == 0)
	{
		train[vagon][seat] = 1;
		std::cout << "Место " << seat + 1 << " в вагоне " << vagon + 1 << " забронировано\n";
	}
	else
	{
		std::cout << "Место уже занято\n";
	}
}
void freeSeat(int train[vagons][seats], int vagon, int seat)
{
	if (train[vagon][seat] == 1) {
		train[vagon][seat] = 0;
		std::cout << "Место " << seat + 1 << " в вагоне " << vagon + 1 << " освобождено\n";
	}
	else {
		std::cout << "Место уже свободно\n";
	}
}

int getFreeSeatsInVagon(int train[vagons][seats], int vagon)
{
	int count = 0;
	for (int j = 0; j < seats; j++)
	{
		if (train[vagon][j] == 0)
		{
			count++;
		}
	}
	return count;
}
int getTotalFreeSeats(int train[vagons][seats])
{
	int total = 0;
	for (int i = 0; i < vagons; i++)
	{
		total += getFreeSeatsInVagon(train, i);
	}
	return total;
}

void ActionOne(int train[vagons][seats])
{
	int vagon, seat;
	std::cout << "Введите номер вагона (1-18): ";
	std::cin >> vagon;
	std::cout << "Введите номер места (1-36): ";
	std::cin >> seat;

	if (vagon >= 1 && vagon <= 18 && seat >= 1 && seat <= 36) {	
		reserveSeat(train, vagon - 1, seat - 1);
	}
	else {
		std::cout << "Неверные данные\n";
	}
}
void ActionTwo(int train[vagons][seats])
{
	int vagon, seat;
	std::cout << "Введите номер вагона (1-18): ";
	std:: cin >> vagon;
	std::cout << "Введите номер места (1-36): ";
	std::cin >> seat;

	if (vagon >= 1 && vagon <= 18 && seat >= 1 && seat <= 36)
	{
		freeSeat(train, vagon - 1, seat - 1);
	}
	else
	{
		std::cout << "Неверные данные\n";
	}
}
void ActionThree(int train[vagons][seats])
{
	int vagon;
	std::cout << "Введите номер вагона (1-18): ";
	std::cin >> vagon;

	if (vagon >= 1 && vagon <= 18) {
		int freeSeats = getFreeSeatsInVagon(train, vagon - 1);
		std::cout << "Свободных мест в вагоне " << vagon << ": " << freeSeats << "/" << seats << "\n";
	}
	else {
		std::cout << "Неверный номер вагона\n";
	}
}
void ActionFour(int train[vagons][seats])
{
	int totalFree = getTotalFreeSeats(train);
	std::cout << "Общее число свободных мест: " << totalFree << "/" << vagons * seats << "\n";
}

void Menu()
{
	std::cout << "Выберите действие:\n";
	std::cout << "1. Забронировать место\n";
	std::cout << "2. Очистить место\n";
	std::cout << "3. Определить сколько свободных мест в вагоне\n";
	std::cout << "4. Определить сколько свободных мест в поезде\n";
	std::cout << "5. Показать поезд\n";
	std::cout << "0. Выход\n";
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	srand(time(NULL));
	int choose = 2;
	int train[vagons][seats];
	int wih = 0;
	
	std::cout << "Нужно ли рандомно заполнить поезд?\nОтвет (1 - да, 0 - нет): ";
	std::cin >> choose;
	while (wih == 0)
	{
		if (choose == 1)
		{
			YesFillTrain(train);
			wih += 1;
		}
		else if (choose == 0)
		{
			NoFillTrain(train);
			wih += 1;
		}
		else
		{
			system("cls");
			std::cout << "Ошибка\n";
			std::cout << "Нужно ли рандомно заполнить поезд?\nОтвет (1 - да, 0 - нет):";
			std::cin >> choose;
		}
	}
	wih = 0;

	do
	{
		Menu();
		std::cout << "Выбор: ";
		std::cin >> choose;

		switch (choose)
		{
		case 1:
		{
			ActionOne(train);
			break;
		}
		case 2:
		{
			ActionTwo(train);
			break;
		}
		case 3:
		{
			ActionThree(train);
			break;
		}
		case 4:
		{
			ActionFour(train);
			break;
		}
		case 5:
		{
			ShowTrain(train);
			break;	
		}
		case 0:
		{
			std::cout << "Выход из программы...";
			break;
		}
		default:
		{
			std::cout << "Неверный выбор\n";
			break;
		}
		}
	} while (choose != 0); 


	return 0;
}