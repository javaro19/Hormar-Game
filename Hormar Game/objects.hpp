#pragma once
#include <vector>
#include <string>

struct Player {
	std::string nickname;
	unsigned int uid = 0;
	unsigned int mora = 1000;
	int hp = 100;
	unsigned int max_hp = 100;
	unsigned int exp = 100;
	unsigned int lvl = 1;
	unsigned int health_potions = 1;
	unsigned int hit_power = 15;
	unsigned int matches = 0;
	unsigned int wins = 0;
	unsigned int draws = 0;
	unsigned int escape = 0;
	unsigned int heal = 0;
	double power_score = (double)hit_power * hit_power / (max_hp + 50);
	std::vector<int> equipment = { 0,0,0,0,0,0 };
};

struct Game {
	const std::vector<std::string> NAME = { "Hormar Game", "Hormar - Game" };
	const std::string AUTHOR = "JavarOwO";
	const std::string STUDIO = "Javar S.A.";
	const unsigned long long LICENCE_KEY = 816785631;
	const double VERSION = 0.5;
	unsigned int chapter = 1;
};

struct Enemy {
	unsigned int hit_power_base = 5;
};

struct BazarPrice {
	const int OSTRZE = 145;
	const int SZTYLET = 170;
};