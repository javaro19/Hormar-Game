// Copyright (C) 2026-2027 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "utils.hpp"

#include <string>
#include <string_view>
#include <array>
#include <utility>
#include <cstdint>
#include <cstddef>
#include <algorithm>

enum class Gender {
	NONE,
	FEMALE,
	MALE
};

enum itemID {
	EMPTY_ID = 0,
	SZTYLET_ID = 1,
	KUSZA_ID = 2,
	JAD_POTWORA_ID = 3,
	KOLCZUGA_ID = 4,
	OSTRZE_ID = 5
};

class Player {
public:
	Player() = default;

	Player(std::string nickname, Gender gender, std::string uid)
		: nickname_{ std::move(nickname) },
		uid_{ std::move(uid) },
		gender_{ gender } {
	}

	[[nodiscard]] std::string_view get_nickname() const noexcept { return nickname_; }
	[[nodiscard]] std::string_view get_uid() const noexcept { return uid_; }
	[[nodiscard]] Gender get_gender() const noexcept { return gender_; }
	[[nodiscard]] std::uint32_t get_mora() const noexcept { return mora_; }
	[[nodiscard]] std::uint32_t get_hp() const noexcept { return hp_; }
	[[nodiscard]] std::uint32_t get_max_hp() const noexcept { return max_hp_; }
	[[nodiscard]] std::uint32_t get_exp() const noexcept { return exp_; }
	[[nodiscard]] std::uint32_t get_lvl() const noexcept { return lvl_; }
	[[nodiscard]] std::uint32_t get_health_potions() const noexcept { return health_potions_; }
	[[nodiscard]] std::uint32_t get_lottery_tickets() const noexcept { return lottery_tickets_; }
	[[nodiscard]] std::uint32_t get_hit_power() const noexcept { return hit_power_; }
	[[nodiscard]] std::uint32_t get_matches() const noexcept { return matches_; }
	[[nodiscard]] std::uint32_t get_wins() const noexcept { return wins_; }
	[[nodiscard]] std::uint32_t get_escapes() const noexcept { return escapes_; }
	[[nodiscard]] std::uint32_t get_heals() const noexcept { return heals_; }
	[[nodiscard]] std::uint32_t get_honor() const noexcept { return honor_; }
	[[nodiscard]] std::uint32_t get_low_honor_threshold() const noexcept { return low_honor_threshold_; }
	[[nodiscard]] const std::array<std::uint32_t, 12>& get_equipment() const noexcept { return equipment_; }
	[[nodiscard]] double get_power_score() const noexcept {
		return static_cast<double>(hit_power_) * static_cast<double>(hit_power_) / (static_cast<double>(max_hp_) + 50.0);
	}

	void set_nickname(std::string nickname) noexcept { nickname_ = std::move(nickname); }
	void set_uid(std::string uid) noexcept { uid_ = std::move(uid); }
	void set_gender(Gender gender) noexcept { gender_ = gender; }
	void set_mora(std::uint32_t mora) noexcept { mora_ = mora; }
	void set_hp(std::uint32_t hp) noexcept { hp_ = std::min(hp, max_hp_); }
	void set_exp(std::uint32_t exp) noexcept { exp_ = exp; }
	void set_lvl(std::uint32_t lvl) noexcept { lvl_ = lvl; }
	void set_health_potions(std::uint32_t potions) noexcept { health_potions_ = potions; }
	void set_lottery_tickets(std::uint32_t tickets) noexcept { lottery_tickets_ = tickets; }
	void set_hit_power(std::uint32_t hit_power) noexcept { hit_power_ = hit_power; }
	void set_honor(std::uint32_t points) noexcept { honor_ = points; }

	void add_mora(std::uint32_t amount) noexcept { mora_ += amount; }

	[[nodiscard]] bool spend_mora(std::uint32_t amount) noexcept {
		if (amount > mora_) { return false; }
		mora_ -= amount;
		return true;
	}

	[[nodiscard]] bool is_alive() const noexcept { return hp_ > 0; }

	[[nodiscard]] bool take_damage(std::uint32_t damage) noexcept {
		hp_ -= std::min(hp_, damage);
		return is_alive();
	}

	void heal() noexcept { hp_ = static_cast<std::uint32_t>(max_hp_); }

	[[nodiscard]] bool use_health_potion() noexcept {
		if (health_potions_ == 0) { return false; }
		--health_potions_;
		++heals_;
		heal();
		return true;
	}

	void add_exp(std::uint32_t amount) noexcept { exp_ += amount; }

	[[nodiscard]] bool spend_exp(std::uint32_t value) noexcept {
		if (value > exp_) { return false; }
		exp_ -= value;
		return true;
	}

	void add_lvl(std::uint32_t value = 1) noexcept { lvl_ += value; }
	void add_lottery_tickets(std::uint32_t tickets) noexcept { lottery_tickets_ += tickets; }
	void spend_lottery_tickets(std::uint32_t tickets = 1) noexcept { lottery_tickets_ -= tickets; }
	void add_hit_power(std::uint32_t power) noexcept { hit_power_ += power; }
	void add_match(std::uint32_t matches = 1) noexcept { matches_ += matches; }
	void add_win(std::uint32_t wins = 1) noexcept { wins_ += wins; }
	void add_escape(std::uint32_t escapes = 1) noexcept { escapes_ += escapes; }
	void add_heal(std::uint32_t heals = 1) noexcept { heals_ += heals; }
	void add_health_potions(std::uint32_t potions = 1) noexcept { health_potions_ += potions; }
	void add_honor(std::uint32_t points) noexcept { honor_ += points; }
	void spend_honor(std::uint32_t points) noexcept { honor_ -= std::min(honor_, points); }

	[[nodiscard]] bool add_item(std::size_t idx, std::uint32_t item_id) noexcept {
		if (idx >= equipment_.size() || (item_id < 1 || item_id > 5)) { return false; }
		equipment_[idx] = item_id;
		return true;
	}

	[[nodiscard]] std::size_t remove_item(std::uint32_t item_id, std::size_t count) noexcept {
		std::size_t removed_count{ 0 };
		for (auto& slot : equipment_) {
			if (removed_count == count) { break; }
			if (slot == item_id) {
				slot = EMPTY_ID;
				++removed_count;
			}
		}
		return removed_count;
	}

	[[nodiscard]] bool has_low_honor() const noexcept { return honor_ <= low_honor_threshold_; }
private:
	std::string nickname_{};
	std::string uid_{};
	Gender gender_{ Gender::NONE };
	std::uint32_t mora_{ 1000 };
	std::uint32_t hp_{ 100 };
	std::uint32_t max_hp_{ 100 };
	std::uint32_t exp_{ 100 };
	std::uint32_t lvl_{ 1 };
	std::uint32_t health_potions_{ 1 };
	std::uint32_t lottery_tickets_{ 0 };
	std::uint32_t hit_power_{ 15 };
	std::uint32_t matches_{ 0 };
	std::uint32_t wins_{ 0 };
	std::uint32_t escapes_{ 0 };
	std::uint32_t heals_{ 0 };
	std::uint32_t honor_{ 100 };
	std::uint32_t low_honor_threshold_{ 50 };
	std::array<std::uint32_t, 12> equipment_{ 0,0,0,0,0,0,0,0,0,0,0,0 };
};

class Game {
public:
	Game() = default;

	[[nodiscard]] const std::array<std::string_view, 2>& get_name() const noexcept { return NAME_; }
	[[nodiscard]] std::string_view get_name_idx(std::size_t idx) const noexcept { 
		return (idx < NAME_.size()) ? NAME_[idx] : NAME_[0];
	}
	[[nodiscard]] std::string_view get_author() const noexcept { return AUTHOR_; }
	[[nodiscard]] std::string_view get_studio() const noexcept { return STUDIO_; }
	[[nodiscard]] std::string_view get_version() const noexcept { return VERSION_; }
	[[nodiscard]] std::uint32_t get_chapter() const noexcept { return chapter_; }

	void set_chapter(std::uint32_t value) noexcept { chapter_ = value; }
private:
	std::array<std::string_view, 2> NAME_{ "Hormar Game", "Hormar - Game" };
	std::string_view AUTHOR_{ "Mela" };
	std::string_view STUDIO_{ "Mela S.A." };
	std::string_view VERSION_{ "1.4" };
	std::uint32_t chapter_{ 1 };
};

class Enemy {
public:
	Enemy() = default;

	[[nodiscard]] std::uint32_t get_hit_power_base() const noexcept { return hit_power_base_; }
	[[nodiscard]] const std::array<std::string_view, 10>& get_enemies_list() const noexcept { return ENEMIES_LIST_; }
	[[nodiscard]] const std::array<std::string_view, 5>& get_heroes_list() const noexcept { return HEROES_LIST_; }
	[[nodiscard]] std::string_view get_enemy_idx(std::size_t idx) const noexcept { return ENEMIES_LIST_[idx]; }
	[[nodiscard]] std::string_view get_heroes_idx(std::size_t idx) const noexcept { return HEROES_LIST_[idx]; }
	[[nodiscard]] std::uint32_t get_hp() const noexcept { return hp_; }
	[[nodiscard]] std::uint32_t get_max_hp() const noexcept { return max_hp_; }
	[[nodiscard]] std::uint32_t get_heroes_hit_power_base() const noexcept { return heroes_hit_power_base_; }

	void reset_hp() noexcept { hp_ = max_hp_; }

	void add_hit_power_base(std::uint32_t power) noexcept { hit_power_base_ += power; }

	void add_heroes_hit_power_base(std::uint32_t power) noexcept { heroes_hit_power_base_ += power; }

	[[nodiscard]] bool is_alive() const noexcept { return hp_ > 0; }

	[[nodiscard]] bool take_damage(std::uint32_t damage) noexcept {
		hp_ -= std::min(hp_, damage);
		return is_alive();
	}

	[[nodiscard]] bool is_hero() const noexcept {
		std::uint32_t random_number{ static_cast<std::uint32_t>(irandom(1, 25)) };
		if (random_number == 1) { return true; }

		return false;
	}
private:
	std::uint32_t hp_{ 100 };
	std::uint32_t max_hp_{ 100 };
	std::uint32_t hit_power_base_{ 5 };
	std::uint32_t heroes_hit_power_base_{ 20 };
	std::array<std::string_view, 10> ENEMIES_LIST_{ "Ghul", "Mulus", "Tirgios", "Cerber", "Maddok", "Barbatos", "Naheila", "Ozhi", "Szkielet", "Szerp" };
	std::array<std::string_view, 5> HEROES_LIST_{ "Lunar Ecalim", "Prime Domine", "Javar", "Yuki", "Edar" };
};

// ======================================== WIP ========================================

class Kribbler {
public:
	Kribbler() = default;

	[[nodiscard]] std::uint32_t get_hp() const noexcept { return hp_; }
	[[nodiscard]] std::uint32_t get_max_hp() const noexcept { return max_hp_; }
	[[nodiscard]] std::uint32_t get_rage() const noexcept { return rage_; }
	[[nodiscard]] std::uint32_t get_min_rage() const noexcept { return min_rage_; }

	void set_max_hp() noexcept { hp_ = max_hp_; }
	void set_hp(std::uint32_t hp) noexcept { hp_ = std::min(hp, max_hp_); }
	void set_rage(std::uint32_t rage) noexcept { rage_ = std::max(rage, min_rage_); }

	void reset_rage() noexcept { rage_ = min_rage_; }
private:
	std::uint32_t hp_{ 1000 };
	std::uint32_t max_hp_{ 1000 };
	std::uint32_t rage_{ 100 };
	std::uint32_t min_rage_{ 100 };
};

// ======================================== WIP ========================================

struct BazarPrice {
	static constexpr std::uint32_t SZTYLET{ 260 };
	static constexpr std::uint32_t KUSZA{ 713 };
	static constexpr std::uint32_t JAD_POTWORA{ 415 };
	static constexpr std::uint32_t KOLCZUGA{ 432 };
	static constexpr std::uint32_t OSTRZE{ 245 };
	static constexpr std::uint32_t HEAL_POTION{ 540 };
	static constexpr std::uint32_t LOTTERY_TICKET{ 450 };
	static constexpr std::uint32_t FURY_ESSENCE{ 3500 };
};