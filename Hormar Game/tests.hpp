// Copyright (C) 2026 Amelia Misiek (Mela)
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
		honor_add_system(p);
		assert(p.get_honor() > 0);
	}

	{
		Player p{};
		honor_add_system(p);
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
}