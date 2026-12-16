// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "objects.hpp"

#include <cassert>

inline void run_all_tests() {
	{
		Player p{};

		assert(p.get_hp() == 100);
	}
}