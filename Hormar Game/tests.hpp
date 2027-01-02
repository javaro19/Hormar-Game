// Copyright (C) 2026-2027 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"
#include "gameplay.hpp"

#include <cassert>
#include <limits>
#include <cstdint>

inline void run_all_tests() {
	{
		Player p{};
		p.spend_honor(444);
		assert(p.get_honor() == 0);
	}

	{
		Player p{};
		assert(p.get_hp() == 100);
		assert(!p.take_damage(std::numeric_limits<std::uint32_t>::max()));
		assert(p.get_hp() == 0);
	}

	{
		Player p{};
		p.set_hp(0);
		p.heal();
		assert(p.get_hp() == p.get_max_hp());
	}

	{
		Player p{};
		p.spend_honor(std::numeric_limits<std::uint32_t>::max());
		assert(p.get_honor() == 0);
		honor_add_system(p, false);
		assert(p.get_honor() > 0);
	}

	{
		Player p{};
		honor_add_system(p, false);
		assert(p.get_honor() >= 105 && p.get_honor() <= 110);
	}

	{
		Player p{};
		honor_spend_system(p, 15);
		assert(p.get_honor() == 100);
	}

	{
		Player p{};
		p.set_hit_power(100);
		honor_spend_system(p, 1);
		assert(p.get_honor() == 75);
	}

	{
		Player p{};
		p.set_hit_power(100);
		p.set_hp(9);
		honor_spend_system(p, 1);
		assert(p.get_honor() == 100);
	}

	{
		Player p{};
		assert(!p.add_item(19, 9));
		assert(p.add_item(2, 2));
		assert(!p.add_item(19, 2));
	}

	{
		Game g{};
		assert(g.get_name_idx(199) == "Hormar Game");
		assert(g.get_name_idx(199) == g.get_name_idx(0));
		assert(g.get_name_idx(0) == "Hormar Game");
		assert(g.get_name_idx(1) == "Hormar - Game");
	}

	{
		Game g{};
		g.set_chapter(std::numeric_limits<std::uint32_t>::max());
		assert(g.get_chapter() == std::numeric_limits<std::uint32_t>::max());
	}

	{
		Enemy e{};
		assert(e.get_hp() == 100);
		assert(!e.take_damage(std::numeric_limits<std::uint32_t>::max()));
		assert(e.get_hp() == 0);
	}
	
	{
		Enemy e{};
		assert(e.get_enemies_list().size() == 10);
	}

	{
		Player p{};
		p.set_honor(51);
		assert(!p.has_low_honor());
		p.set_honor(50);
		assert(p.has_low_honor());
		p.set_honor(49);
		assert(p.has_low_honor());
	}

	{
		Player p{};
		p.set_gender(Gender::MALE);
		assert(p.get_gender() != Gender::NONE);
	}

	{
		Enemy e{};
		assert(e.get_max_hp() == 100);
	}

	{
		Enemy e{};
		assert(e.get_hp() == e.get_max_hp());
	}

	{
		Enemy e{};
		assert(e.take_damage(99));
		assert(e.get_hp() == 1);
		e.reset_hp();
		assert(e.get_hp() == e.get_max_hp());
	}

	{
		Kribbler k{};
		assert(k.get_max_hp() == 1000);
		assert(k.get_hp() == k.get_max_hp());
	}

	{
		Kribbler k{};
		k.set_hp(1919);
		assert(k.get_hp() == k.get_max_hp());
	}

	{
		Kribbler k{};
		k.set_hp(900);
		assert(k.get_hp() == 900);
		k.set_max_hp();
		assert(k.get_hp() == k.get_max_hp());
	}

	{
		Kribbler k{};
		assert(k.get_rage() == 100);
		assert(k.get_min_rage() == 100);
		assert(k.get_rage() == k.get_min_rage());
	}

	{
		Kribbler k{};
		k.set_rage(444);
		assert(k.get_rage() == 444);
	}

	{
		Kribbler k{};
		assert(k.get_rage() == k.get_min_rage());
		k.set_rage(69);
		assert(k.get_rage() == k.get_min_rage());
	}

	{
		Kribbler k{};
		k.set_rage(2026);
		assert(k.get_rage() == 2026);
		k.reset_rage();
		assert(k.get_rage() == k.get_min_rage());
	}

	{
		Enemy e{};
		assert(e.get_heroes_hit_power_base() == 20);
	}

	{
		Enemy e{};
		assert(e.get_heroes_list().size() == 5);
	}

	{
		Player p{};
		p.set_honor(0);
		assert(p.get_honor() == 0);
		honor_add_system(p, false);
		assert(p.get_honor() >= 5 && p.get_honor() <= 10);
	}

	{
		Player p{};
		p.set_honor(0);
		assert(p.get_honor() == 0);
		honor_add_system(p, true);
		assert(p.get_honor() >= 15 && p.get_honor() <= 30);
	}
}