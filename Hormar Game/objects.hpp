// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <array>
#include <utility>

enum class Gender {
	NONE = 0,
	FEMALE,
	MALE
};

class Player {
public:
	Player() = default;

	Player(std::string nickname, Gender gender, std::string uid)
		: nickname_{ std::move(nickname) },
		  uid_{ std::move(uid) },
		  gender_{ gender } {}

	[[nodiscard]] std::string_view get_nickname() const noexcept { return nickname_; }
	[[nodiscard]] std::string_view get_uid() const noexcept { return uid_; }
	[[nodiscard]] Gender get_gender() const noexcept { return gender_; }
	[[nodiscard]] unsigned int get_mora() const noexcept { return mora_; }
	[[nodiscard]] int get_hp() const noexcept { return hp_; }
	[[nodiscard]] unsigned int get_max_hp() const noexcept { return max_hp_; }
	[[nodiscard]] unsigned int get_exp() const noexcept { return exp_; }
	[[nodiscard]] unsigned int get_lvl() const noexcept { return lvl_; }
	[[nodiscard]] unsigned int get_health_potions() const noexcept { return health_potions_; }
	[[nodiscard]] unsigned int get_lottery_tickets() const noexcept { return lottery_tickets_; }
	[[nodiscard]] unsigned int get_hit_power() const noexcept { return hit_power_; }
	[[nodiscard]] unsigned int get_matches() const noexcept { return matches_; }
	[[nodiscard]] unsigned int get_wins() const noexcept { return wins_; }
	[[nodiscard]] unsigned int get_draws() const noexcept { return draws_; }
	[[nodiscard]] unsigned int get_escapes() const noexcept { return escapes_; }
	[[nodiscard]] unsigned int get_heals() const noexcept { return heals_; }
	[[nodiscard]] const std::vector<int>& get_equipment() const noexcept { return equipment_; }
	[[nodiscard]] double get_power_score() const noexcept {
		return static_cast<double>(hit_power_) * static_cast<double>(hit_power_) / (static_cast<double>(max_hp_) + 50.0);
	}

	void set_nickname(std::string nickname) noexcept { nickname_ = std::move(nickname); }
	void set_uid(std::string uid) noexcept { uid_ = std::move(uid); }
	void set_gender(Gender gender) noexcept { gender_ = gender; }
	void set_mora(unsigned int mora) noexcept { mora_ = mora; }
	void set_hp(int hp) noexcept { hp_ = hp; }
	void set_exp(unsigned int exp) noexcept { exp_ = exp; }
	void set_lvl(unsigned int lvl) noexcept { lvl_ = lvl; }
	void set_health_potions(unsigned int potions) noexcept { health_potions_ = potions; }
	void set_lottery_tickets(unsigned int tickets) noexcept { lottery_tickets_ = tickets; }
	void set_hit_power(unsigned int hit_power) noexcept { hit_power_ = hit_power; }
private:
	std::string nickname_{};
	std::string uid_{};
	Gender gender_{ Gender::NONE };
	unsigned int mora_{ 1000 };
	int hp_{ 100 };
	const unsigned int max_hp_{ 100 };
	unsigned int exp_{ 100 };
	unsigned int lvl_{ 1 };
	unsigned int health_potions_{ 1 };
	unsigned int lottery_tickets_{ 0 };
	unsigned int hit_power_{ 15 };
	unsigned int matches_{ 0 };
	unsigned int wins_{ 0 };
	unsigned int draws_{ 0 };
	unsigned int escapes_{ 0 };
	unsigned int heals_{ 0 };
	[[maybe_unused]] int reputation_{ 100 };
	std::vector<int> equipment_{ 0,0,0,0,0,0,0,0,0,0,0,0 };
};

class Game {
public:
	// xyz
private:
	const std::array<std::string_view, 2> NAME_{ "Hormar Game", "Hormar - Game" };
	const std::string_view AUTHOR_{ "Mela" };
	const std::string_view STUDIO_{ "Mela S.A." };
	const double VERSION_{ 1.1 };
	unsigned int chapter_{ 1 };
};

class Enemy {
public:
	// xyz
private:
	unsigned int hit_power_base{ 5 };
	const std::array<std::string_view, 10> ENEMIES_LIST{ "Ghul", "Mulus", "Tirgios", "Cerber", "Maddok", "Barbatos", "Naheila", "Ozhi", "Szkielet", "Szerp" };
	const std::array<std::string_view, 5> HEROES_LIST{ "Lunar Ecalim", "Prime Domine", "Javar", "Yuki", "Edar" };
};

class BazarPrice {
public:
	// xyz
private:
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