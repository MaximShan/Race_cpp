#include <iostream>
#include "head.h"

void show_menu() {
	
	std::cout << "1. Гонка для наземного транспорта" << std::endl;
	std::cout << "2. Гонка для воздушного транспорта" << std::endl;
	std::cout << "3. Гонка для наземного и воздушного транспорта" << std::endl;
	std::cout << "Выберите тип гонки: ";
}

std::string get_race_name(race_number name) {
	switch (name) {
	case race_land: return "race_land"; break;
	case race_air: return "race_air"; break;
	case race_air_land: return "race_air_land"; break;
	default: return "ошибка выбора !";
	}
}

int start_race(race_number name, int distance) {
	switch (name) {
	case race_land: {
		Race_land r_land(get_race_name(race_land), distance);
		return r_land.run();
		break;
	}
	case race_air: {
		Race_air a_race(get_race_name(race_air),distance);
		return a_race.run();
		break;
	}
	case race_air_land: {
		Race_air_land ai_race(get_race_name(race_air_land),distance);
		return ai_race.run();
		break;
	}
	
	}
}