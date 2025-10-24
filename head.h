#pragma once
#include <string>
#include <iostream>


enum race_number { race_land = 1, race_air, race_air_land };

void show_menu();
std::string get_race_name(race_number name);
int start_race(race_number name, int distance);

class Transport {
protected:
	std::string _name;
	int _distance;
public:
	Transport(std::string name, int distance);

	std::string getName() {
		return _name;
	}

	virtual double calculate_time() const = 0;
};

class Camel : public Transport {
private: 
	double speed = 10;
	double time_before_rest = 30;
	double first_rest = 5;
	double other_rest = 8;
	
public:
	Camel(std::string name, int distance);
	double calculate_time() const override;
};

class Camel_speed : public Transport {
private:
	double speed = 40;
	double time_before_rest = 10;
	double first_rest = 5;
	double second_rest = 6.5;
	double other_rest = 8;
	
public:
	Camel_speed(std::string name, int distance);
	double calculate_time() const override;
};

class Centaur : public Transport {
private:
	double speed = 15;
	double time_before_rest = 8;
	double rest = 2;
public:
	Centaur(std::string name, int distance);
	double calculate_time() const override;
};

class Boots : public Transport {
private:
	double speed = 6;
	double time_before_rest = 60;
	double first_rest = 10;
	double other_rest = 5;

public:
	Boots(std::string name, int distance);
	double calculate_time() const override;
};

class Air_carpet : public Transport {
private:
	double speed = 10;
public:
	Air_carpet(std::string name, int distance);
	double calculate_time() const override;
};

class Eagle : public Transport {
private:
	double speed = 8;
public:
	Eagle(std::string name, int distance);
	double calculate_time() const override;
};

class Broom : public Transport {
private:
	double speed = 20;
public:
	Broom(std::string name, int distance);
	double calculate_time() const override;
};




class Type_race {
protected:
	int _distance;
	std::string _name_race;
	Transport** registered;
	int count;
	int min_capacity;
public:
	Type_race(std::string _name_race, int _distance);
	int run();

	virtual void register_vehicle() = 0;  
	int start_race();
	
	virtual ~Type_race() {
		for (int i = 0; i < count; i++) {
			delete registered[i];
		}
		delete[] registered;
	};
};



class Race_land : public Type_race {

public:
	Race_land(std::string name, int distance);
	~Race_land(); 
	void register_vehicle() override;
	
	
};

class Race_air : public Type_race {
public:
	Race_air(std::string name_land, int distance);
	void register_vehicle() override; 
	
};

class Race_air_land : public Type_race {
public:
	Race_air_land(std::string name_land, int distance);
	void register_vehicle() override;
	
};



