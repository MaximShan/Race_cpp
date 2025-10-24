#include <iostream>
#include "windows.h"
#include "head.h"



int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int choosen_race, distance;

	std::cout << "ƒобро пожаловать в гоночный симул€тор! " << std::endl;
	while (true) {
		show_menu();
		std::cin >> choosen_race;

		race_number select_race = static_cast<race_number>(choosen_race);

		std::cout << "”кажите длинну дистанции (должна быть положительна): ";
		std::cin >> distance;
		int result = start_race(select_race, distance);

		if (result == 2) break;
		

	}


	return EXIT_SUCCESS;
}