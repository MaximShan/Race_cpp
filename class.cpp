#include "head.h"
#include <string>
#include <windows.h>
#include <algorithm>
#include <iomanip>



Transport::Transport(std::string name, int distance) : _name(name), _distance(distance) {}

#pragma region
Camel::Camel(std::string name, int distance) : Transport(name, distance) {}
double Camel::calculate_time() const {
    double time_without_rest = _distance / speed;
    int way_without_rest = static_cast<int>(time_without_rest / time_before_rest);
    int count_rest = (time_without_rest / time_before_rest == way_without_rest) ?
        way_without_rest - 1 : way_without_rest;
    double total_rest = (count_rest > 0 ? first_rest : 0) +
        (count_rest > 1 ? (count_rest - 1) * other_rest : 0);
    return time_without_rest + total_rest;
}

Camel_speed::Camel_speed(std::string name, int distance) : Transport(name, distance) {}
double Camel_speed::calculate_time() const {
    double time_without_rest = _distance / speed;
    int way_without_rest = static_cast<int>(time_without_rest / time_before_rest);
    int count_rest = (time_without_rest / time_before_rest == way_without_rest) ?
        way_without_rest - 1 : way_without_rest;
    double total_rest = (count_rest == 0 ? 0 :
        count_rest == 1 ? first_rest :
        count_rest == 2 ? first_rest + second_rest :
        (first_rest + second_rest) + (count_rest - 2) * other_rest);
    return time_without_rest + total_rest;
}

Centaur::Centaur(std::string name, int distance) : Transport(name, distance) {}
double Centaur::calculate_time() const {
    double time_without_rest = _distance / speed;
    int way_without_rest = static_cast<int>(time_without_rest / time_before_rest);
    int count_rest = (time_without_rest / time_before_rest == way_without_rest) ?
        way_without_rest - 1 : way_without_rest;
    double total_rest = count_rest * rest;
    return total_rest + time_without_rest;
}

Boots::Boots(std::string name, int distance) : Transport(name, distance) {}
double Boots::calculate_time() const {
    double time_without_rest = _distance / speed;
    int way_without_rest = static_cast<int>(time_without_rest / time_before_rest);
    int count_rest = (time_without_rest / time_before_rest == way_without_rest) ?
        way_without_rest - 1 : way_without_rest;
    double total_rest = (count_rest > 0 ? first_rest : 0) +
        (count_rest > 1 ? (count_rest - 1) * other_rest : 0);
    return time_without_rest + total_rest;
}

Air_carpet::Air_carpet(std::string name, int distance) : Transport(name, distance) {}
double Air_carpet::calculate_time() const {
    if (_distance < 1000)
        return _distance / speed;
    else if (_distance < 5000)
        return _distance * 0.97 / speed;
    else if (_distance < 10000)
        return _distance * 0.90 / speed;
    else
        return _distance * 0.95 / speed;
}

Broom::Broom(std::string name, int distance) : Transport(name, distance) {}
double Broom::calculate_time() const {
    int percent = _distance / 1000;
    return _distance * (1 - percent * 0.01) / speed;
}

Eagle::Eagle(std::string name, int distance) : Transport(name, distance) {}
double Eagle::calculate_time() const {
    return _distance * 0.94 / speed;
}
#pragma endregion


Type_race::Type_race(std::string name_race, int distance) : _name_race(name_race), _distance(distance), count(0), min_capacity(2) {
    registered = nullptr;
}



int Type_race::run() {
    while (true) {
        if (count < min_capacity) {
            std::cout << "\n\nДолжно быть зарегистрировано хотя бы " << min_capacity << " транспортных средства\n";
            std::cout << "1. Зарегистрировать транспорт\n";
            std::cout << "Выберите действие: ";

            int action;
            std::cin >> action;
            std::cin.ignore(1000, '\n');

            if (action == 1) {
                register_vehicle();
            }
            else {
                std::cout << "Неверный выбор. Повторите.\n";
            }
        }
        else {
            std::cout << "\n1. Зарегистрировать транспорт\n";
            std::cout << "2. Начать гонку\n";
            std::cout << "Выберите действие: ";

            int action;
            std::cin >> action;
            std::cin.ignore(1000, '\n');

            if (action == 1) {
                register_vehicle();
            }
            else if (action == 2) {

                int choice = start_race();
                if (choice == 2) {
                    return 2;
                }

                return 1;
            }
            else {
                std::cout << "Неверный выбор. Повторите.\n";
            }
        }
    }
}

int Type_race::start_race() {
    std::cout << "\nРезультаты гонки:\n";
    double* data = new double[count];
    std::string* names = new std::string[count];

    for (int i = 0; i < count; i++) {
        data[i] = registered[i]->calculate_time();
        names[i] = registered[i]->getName();
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (data[i] > data[j]) {
                std::swap(data[i], data[j]);
                std::swap(names[i], names[j]);
            }
        }
    }

    int place = 1;
    for (int i = 0; i < count; ++i) {
        if (data[i] == static_cast<int>(data[i])) {
            std::cout << place << ". " << names[i] << ": " << static_cast<int>(data[i]) << std::endl;
        }
        else {
            std::cout << place << ". " << names[i] << ": " << std::fixed << std::setprecision(2) << data[i] << std::endl;
        }
        ++place;
    }



    delete[] data;
    delete[] names;

    std::cout << "\n\n1. Провести еще одну гонку\n";
    std::cout << "2.Выйти\n";
    std::cout << "Выберите действие: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(1000, '\n');

    return choice;


}



// Race land

Race_land::Race_land(std::string name_land, int distance) : Type_race(name_land, distance){
    
}

Race_land::~Race_land() {
    
}

void Race_land::register_vehicle() {
    while (true) {
        if (count == 0) {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
        }
        else {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
            std::cout << "Зарегистрированные транспортные средства: ";
            for (int i = 0; i < count; ++i) {
                std::cout << registered[i]->getName();
                if (i != count - 1)
                    std::cout << ", ";
            }
            std::cout << "\n";
        }

        
        std::cout << "1. Ботинки-вездеходы\n";
        std::cout << "2. Метла\n";
        std::cout << "3. Верблюд\n";
        std::cout << "4. Кентавр\n";
        std::cout << "5. Орёл\n";
        std::cout << "6. Верблюд-быстроходный\n";
        std::cout << "7. Ковёр-самолёт\n";
        std::cout << "0. Завершить регистрацию\n";
        std::cout << "Выберите транспорт или 0 для завершения регистрации: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(1000, '\n');

        

        
        if (choice == 0) {
            if (count < min_capacity) {
                break;
            }
            else {
                
                return;
            }
        }

       
        if (choice < 1 || choice > 7) {
            std::cout << "\nНекорректный выбор!";
            continue;
        }

        if (choice == 2 || choice == 5 || choice == 7) {
            std::cout << "\nПопытка зарегистрировать неправильный тип транспортного средства!";
            continue;
        }

        std::string name;
        Transport* vehicle = nullptr;

        switch (choice) {
        case 1:
            name = "Ботинки-вездеходы";
            vehicle = new Boots(name, _distance);
            break;
        case 3:
            name = "Верблюд";
            vehicle = new Camel(name, _distance);
            break;
        case 4:
            name = "Кентавр";
            vehicle = new Centaur(name, _distance);
            break;
        case 6:
            name = "Верблюд-быстроходный";
            vehicle = new Camel_speed(name, _distance);
            break;
        }

        if (vehicle != nullptr) {
            bool already_registered = false;

            
            for (int i = 0; i < count; i++) {
                if (registered[i]->getName() == vehicle->getName()) {
                    already_registered = true;
                    break;
                }
            }

            if (already_registered) {
                std::cout<< "\n" << vehicle->getName() << " уже зарегистрирован!";
                delete vehicle; 
            }
            else {
          
                Transport** temp = new Transport * [count + 1];
                for (int i = 0; i < count; ++i) {
                    temp[i] = registered[i];
                }
                temp[count] = vehicle;
                delete[] registered;
                registered = temp;
                ++count;

                std::cout << "\n" << name << " успешно зарегистрирован!";
            }
        }
    }
}




// Race air

Race_air::Race_air(std::string name_land, int distance) : Type_race(name_land, distance) {}

void Race_air::register_vehicle() {
    while (true) {
        if (count == 0) {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
        }
        else {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
            std::cout << "Зарегистрированные транспортные средства: ";
            for (int i = 0; i < count; ++i) {
                std::cout << registered[i]->getName();
                if (i != count - 1)
                    std::cout << ", ";
            }
            std::cout << "\n";
        }


        std::cout << "1. Ботинки-вездеходы\n";
        std::cout << "2. Метла\n";
        std::cout << "3. Верблюд\n";
        std::cout << "4. Кентавр\n";
        std::cout << "5. Орёл\n";
        std::cout << "6. Верблюд-быстроходный\n";
        std::cout << "7. Ковёр-самолёт\n";
        std::cout << "0. Завершить регистрацию\n";
        std::cout << "Выберите транспорт или 0 для завершения регистрации: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(1000, '\n');




        if (choice == 0) {
            if (count < min_capacity) {
                
                break;
            }
            else {

                return;
            }
        }


        if (choice < 1 || choice > 7) {
            std::cout << "\nНекорректный выбор!";
            continue;
        }

        if (choice == 1 || choice == 3 || choice == 4 || choice == 6) {
            std::cout << "\nПопытка зарегистрировать неправильный тип транспортного средства!";
            continue;
        }

        std::string name;
        Transport* vehicle = nullptr;

        switch (choice) {
        case 2:
            name = "Метла";
            vehicle = new Broom(name, _distance);
            break;
        case 5:
            name = "Орел";
            vehicle = new Eagle(name, _distance);
            break;
        case 7:
            name = "Ковер-самолет";
            vehicle = new Air_carpet(name, _distance);
            break;
        
        }

        if (vehicle != nullptr) {
            bool already_registered = false;


            for (int i = 0; i < count; i++) {
                if (registered[i]->getName() == vehicle->getName()) {
                    already_registered = true;
                    break;
                }
            }

            if (already_registered) {
                std::cout << "\n" << vehicle->getName() << " уже зарегистрирован!";
                delete vehicle;
            }
            else {

                Transport** temp = new Transport * [count + 1];
                for (int i = 0; i < count; ++i) {
                    temp[i] = registered[i];
                }
                temp[count] = vehicle;
                delete[] registered;
                registered = temp;
                ++count;

                std::cout << "\n" << name << " успешно зарегистрирован!";
            }
        }
    }
}


// Race air land
Race_air_land::Race_air_land(std::string name_land, int distance) : Type_race(name_land, distance) {}

void Race_air_land::register_vehicle() {
    while (true) {
        if (count == 0) {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
        }
        else {
            std::cout << "\n\nГонка для наземного транспорта. Расстояние " << _distance << ":\n";
            std::cout << "Зарегистрированные транспортные средства: ";
            for (int i = 0; i < count; ++i) {
                std::cout << registered[i]->getName();
                if (i != count - 1)
                    std::cout << ", ";
            }
            std::cout << "\n";
        }


        std::cout << "1. Ботинки-вездеходы\n";
        std::cout << "2. Метла\n";
        std::cout << "3. Верблюд\n";
        std::cout << "4. Кентавр\n";
        std::cout << "5. Орёл\n";
        std::cout << "6. Верблюд-быстроходный\n";
        std::cout << "7. Ковёр-самолёт\n";
        std::cout << "0. Завершить регистрацию\n";
        std::cout << "Выберите транспорт или 0 для завершения регистрации: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(1000, '\n');




        if (choice == 0) {
            if (count < min_capacity) {
                
                break;
            }
            else {

                return;
            }
        }


        if (choice < 1 || choice > 7) {
            std::cout << "\nНекорректный выбор!";
            continue;
        }

        

        std::string name;
        Transport* vehicle = nullptr;

        switch (choice) {

        case 1:
            name = "Ботинки-вездеходы";
            vehicle = new Boots(name, _distance);
            break;
        case 2:
            name = "Метла";
            vehicle = new Broom(name, _distance);
            break;
        case 3:
            name = "Верблюд";
            vehicle = new Camel(name, _distance);
            break;
        case 4:
            name = "Кентавр";
            vehicle = new Centaur(name, _distance);
            break;
        case 5:
            name = "Орел";
            vehicle = new Eagle(name, _distance);
            break;
        case 6:
            name = "Верблюд-быстроходный";
            vehicle = new Camel_speed(name, _distance);
            break;
        case 7:
            name = "Ковер-самолет";
            vehicle = new Air_carpet(name, _distance);
            break;

        }

        if (vehicle != nullptr) {
            bool already_registered = false;


            for (int i = 0; i < count; i++) {
                if (registered[i]->getName() == vehicle->getName()) {
                    already_registered = true;
                    break;
                }
            }

            if (already_registered) {
                std::cout<< "\n" << vehicle->getName() << " уже зарегистрирован!";
                delete vehicle;
            }
            else {

                Transport** temp = new Transport * [count + 1];
                for (int i = 0; i < count; ++i) {
                    temp[i] = registered[i];
                }
                temp[count] = vehicle;
                delete[] registered;
                registered = temp;
                ++count;

                std::cout << "\n" << name << " успешно зарегистрирован!";
            }
        }
    }
}


