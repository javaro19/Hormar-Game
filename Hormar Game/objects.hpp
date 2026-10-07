#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <array>

enum class Gender {
	NONE = 0,
	FEMALE,
	MALE
};

struct Player {
	std::string nickname{};
	Gender gender{ Gender::NONE };
	unsigned int uid{ 0 };
	unsigned int mora{ 1000 };
	int hp{ 100 };
	unsigned int max_hp{ 100 };
	unsigned int exp{ 100 };
	unsigned int lvl{ 1 };
	unsigned int health_potions{ 1 };
	unsigned int lottery_tickets{ 0 };
	unsigned int hit_power{ 15 };
	unsigned int matches{ 0 };
	unsigned int wins{ 0 };
	unsigned int draws{ 0 };
	unsigned int escape{ 0 };
	unsigned int heal{ 0 };
	int reputation{ 100 };
	double power_score{ static_cast<double>(hit_power) * static_cast<double>(hit_power) / (static_cast<double>(max_hp) + 50.0) };
	std::vector<int> equipment{ 0,0,0,0,0,0,0,0,0,0,0,0 };
};

struct Game {
	const std::array<std::string_view, 2> NAME{ "Hormar Game", "Hormar - Game" };
	const std::string_view AUTHOR{ "Mela" };
	const std::string_view STUDIO{ "Mela S.A." };
	const std::string_view LICENCE_KEY{ "816785631" };
	const double VERSION{ 0.9 };
	unsigned int chapter{ 1 };
};

struct Enemy {
	unsigned int hit_power_base{ 5 };
	const std::array<std::string_view, 10> ENEMIES_LIST{ "Ghul", "Mulus", "Tirgios", "Cerber", "Maddok", "Barbatos", "Naheila", "Ozhi", "Szkielet", "Szerp" };
	const std::array<std::string_view, 5> HEROES_LIST{ "Lunar Ecalim", "Prime Domine", "Javar", "Yuki", "Edar" };
};

struct BazarPrice {
	const int SZTYLET{ 260 };
	const int KUSZA{ 713 };
	const int JAD_POTWORA{ 415 };
	const int KOLCZUGA{ 432 };
	const int OSTRZE{ 245 };
	const int HEAL_POTION{ 540 };
	const int LOTTERY_TICKET{ 450 };
	const int POWER_AMULET{ 3500 };
};

enum itemID {
	EMPTY_ID = 0,
	SZTYLET_ID = 1,
	KUSZA_ID = 2,
	JAD_POTWORA_ID = 3,
	KOLCZUGA_ID = 4,
	OSTRZE_ID = 5
};