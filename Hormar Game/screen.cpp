// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "screen.hpp"
#include "utils.hpp"
#include "choice.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <string>
#include <cstdlib>
#include <print>
#include <cstdio>
#include <cstddef>
#include <algorithm>
#include <cstdint>

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	while (true) {
		console_clear();

		std::print(
			"========================================\n"
			"              {}\n"
			"========================================\n\n"
			"  Postać: {}\n"
			"  Akt: {} / 4\n"
			"  Mora: {}\n"
			"  Poziom postaci: {}\n"
			"  HP: {} / 100\n\n"
			"========================================\n\n"
			"  1. Walka\n"
			"  2. Apteczka\n"
			"  3. Ekwipunek\n"
			"  4. Bazar\n"
			"  5. Statystyki\n"
			"  0. Wyjście\n\n"
			"----------------------------------------\n"
			" > ",
			to_upper(static_cast<std::string>(game.get_name_idx(0))),
			player.get_nickname(),
			game.get_chapter(),
			player.get_mora(),
			player.get_lvl(),
			player.get_hp()
		);

		menu_choice(player, game, enemy, bprice);
	}
}

void welcome_screen(Game& game) {
	console_clear();
	std::string space{ "     " };

	std::print("\n");
	std::ranges::for_each(game.get_name_idx(1), [&](char c) {
		std::println("{}{}", space, c);
		space += " ";
		wait_ms(350);
	});

	wait_s(3);

	console_clear();
}

void start_history(Player& player, Game& game) {
	console_clear();
	
	std::string text1{}, text2{}, text3{};

	if (player.get_gender() == Gender::FEMALE) {
		text1 = "\n Pewnego razu " + static_cast<std::string>(player.get_nickname()) + ", najlepsza wojowniczka królestwa,\n dostała zadanie od dowódcy: zabić smoka zwanego Kribblerem,\n który terroryzował pobliskie wioski.\n Zadanie było ekstremalnie niebezpieczne,\n ale ona nie zawahała się ani przez chwilę.";

		text2 = " Dzielna łowczyni bez zbędnego wahania wyruszyła w drogę.\n Pierwszym przystankiem był zagajnik Ghuli,\n gdzieś na południe od miasta zwanego Torneg.\n Przy dobrych wiatrach podróż powinna trwać nie dłużej niż dwa tygodnie.";

		text3 = " W trakcie wyprawy napotkała ona jednak wiele niebezpieczeństw.\n By pokonać Kribblera, musiała stawić im czola.\n Los miał jednak co do niej inne plany...";
	} else {
		text1 = "\n Pewnego razu " + static_cast<std::string>(player.get_nickname()) + ", najlepszy wojownik królestwa,\n dostał zadanie od dowódcy: zabić smoka zwanego Kribblerem,\n który terroryzował pobliskie wioski.\n Zadanie było ekstremalnie niebezpieczne,\n ale on nie zawahał się ani przez chwilę.";

		text2 = " Dzielny łowca bez zbędnego wahania wyruszył w drogę.\n Pierwszym przystankiem był zagajnik Ghuli,\n gdzieś na południe od miasta zwanego Torneg.\n Przy dobrych wiatrach podróż powinna trwać nie dłużej niż dwa tygodnie.";

		text3 = " W trakcie wyprawy napotkał on jednak wiele niebezpieczeństw.\n By pokonać Kribblera, musiał stawić im czola.\n Los miał jednak co do niego inne plany...";
	}

	std::string text4{ "\n Gra " + static_cast<std::string>(game.get_name_idx(0)) + " opiera się na klasycznym systemie RPG.\n Producentem i wydawcą jest studio " + static_cast<std::string>(game.get_studio()) + "\n Wszelkie prawa zastrzeżone." };

	std::string text5{ "\n Powodzenia, " + static_cast<std::string>(player.get_nickname()) + "!" };

	std::uint32_t load_time_1{ static_cast<std::uint32_t>(irandom(65, 85)) };

	std::ranges::for_each(text1, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(2);

	std::ranges::for_each(text2, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(2);

	std::ranges::for_each(text3, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(1);

	std::print("\n\n\n");
	print_continue_prompt();
	std::print("\n");

	get();

	console_clear();

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	wait_s(4);

	console_clear();

	std::ranges::for_each(text5, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(65);
	});

	wait_s(3);

	console_clear();
}

void game_over_screen(Player& player, Game& game) {
	console_clear();

	std::string text1{}, text2{}, text3{};

	if (player.get_gender() == Gender::FEMALE) {
		text1 = "\n Mimo że " + static_cast<std::string>(player.get_nickname()) + " poległa podczas swojej\n bohaterskiej wędrówki, jej odwaga pozostanie w pamięci.\n Królestwo opłakuje swoją najlepszą wojowniczkę.";

		text2 = " Kribbler, smok z piekła rodem, odebrał jej życie.\n Ale legenda o dzielnej łowczyni potworów nigdy nie zginie.";

		text3 = " Wioski, które miała chronić, wspominają ją z szacunkiem.\n " + static_cast<std::string>(player.get_nickname()) + " stała się symbolem odwagi, nawet w śmierci.\n Królestwo nigdy o niej nie zapomni.";
	} else {
		text1 = "\n Mimo że " + static_cast<std::string>(player.get_nickname()) + " poległ podczas swojej\n bohaterskiej wędrówki, jego odwaga pozostanie w pamięci.\n Królestwo opłakuje swojego najlepszego wojownika.";

		text2 =  "Kribbler, smok z piekła rodem, odebrał mu życie.\n Ale legenda o dzielnym łowcy potworów nigdy nie zginie.";

		text3 = " Wioski, które miał chronić, wspominają go z szacunkiem.\n " + static_cast<std::string>(player.get_nickname()) + " stał się symbolem odwagi, nawet w śmierci.\n Królestwo nigdy o nim nie zapomni.";
	}

	std::string text4{ "\n Dziękujemy za grę w " + static_cast<std::string>(game.get_name_idx(0)) + ".\n Całe studio " + static_cast<std::string>(game.get_studio()) + " docenia Twoją odwagę i poświęcenie dla królestwa!" };

	std::ranges::for_each(text1, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(2);

	std::ranges::for_each(text2, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(2);

	std::ranges::for_each(text3, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	wait_s(1);

	std::print("\n\n\n");
	print_continue_prompt();
	std::print("\n");

	get();

	console_clear();

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	std::print("\n");

	get();

	exit(OK);
}

void equipment(Player& player) {
	console_clear();

	std::size_t sztylet_count{ 0 },
		kusza_count{ 0 },
		jad_potwora_count{ 0 },
		kolczuga_count{ 0 },
		ostrze_count{ 0 };

	std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
		switch (slot) {
		case SZTYLET_ID:
			++sztylet_count;
			break;
		case KUSZA_ID:
			++kusza_count;
			break;
		case JAD_POTWORA_ID:
			++jad_potwora_count;
			break;
		case KOLCZUGA_ID:
			++kolczuga_count;
			break;
		case OSTRZE_ID:
			++ostrze_count;
			break;
		}
	});

	std::print(
		"========================================\n"
		"             EKWIPUNEK                 \n"
		"========================================\n\n"
		"  Mikstura zdrowia: x{}\n"
		"  Los na loterie: x{}\n"
		"  Sztylet: x{}\n"
		"  Kusza: x{}\n"
		"  Jad Potwora: x{}\n"
		"  Kolczuga: x{}\n"
		"  Ostrze: x{}\n\n"
		"----------------------------------------\n\n"
		" Kliknij przycisk [ ENTER ] aby wrócić",
		player.get_health_potions(),
		player.get_lottery_tickets(),
		sztylet_count,
		kusza_count,
		jad_potwora_count,
		kolczuga_count,
		ostrze_count
	);

	get();

	return;
}

void stats(Player& player, Game& game) {
	std::print(
		"========================================\n"
		"             STATYSTYKI                 \n"
		"========================================\n\n"
		"  Nick: {}\n"
		"  Akt: {}\n"
		"  Mora: {}\n"
		"  Poziom postaci: {}\n"
		"  Punkty doświadczenia: {}\n"
		"  HP: {} / 100\n"
		"  Siła uderzenia: {}\n"
		"  Wskaźnik mocy: {:.2f}\n"
		"  Rozegrane walki: {}\n"
		"  Wygrane walki: {}\n"
		"  Zremisowane walki: {}\n"
		"  Porzucone walki: {}\n"
		"  Użyte mikstury leczenia: {}\n\n"
		"----------------------------------------\n\n"
		" Kliknij przycisk [ ENTER ] aby wrócić",
		player.get_nickname(),
		game.get_chapter(),
		player.get_mora(),
		player.get_lvl(),
		player.get_exp(),
		player.get_hp(),
		player.get_hit_power(),
		player.get_power_score(),
		player.get_matches(),
		player.get_wins(),
		player.get_draws(),
		player.get_escapes(),
		player.get_heals()
	);

	get();

	return;
}

void healing_menu(Player& player) {
	while (true) {
		console_clear();

		std::print(
			"========================================\n"
			"                APTECZKA                \n"
			"========================================\n\n"
			"  HP: {} / 100\n"
			"  Mikstura zdrowia: x{}\n\n"
			"========================================\n\n"
			"  1. Użyj mikstury\n"
			"  2. Powrót\n\n"
			"----------------------------------------\n"
			" > ",
			player.get_hp(),
			player.get_health_potions()
		);

		if (healing_choice(player)) {
			return;
		}
	}
}

void bazar_menu(Player& player, BazarPrice bprice) {
	while(true) {
		console_clear();

		std::print(
			"========================================\n"
			"                 BAZAR                  \n"
			"========================================\n\n"
			"  1. Kowal Borko\n"
			"  2. Mag Lahib\n"
			"  3. Tropicielka Zireael\n"
			"  4. Kanciarz Mietek\n"
			"  5. Alchemik Ronin\n"
			"  0. Powrót\n\n"
			"----------------------------------------\n"
			" > "
		);

		if (bazar_choice(player, bprice)) {
			return;
		}
	}
}

void print_combat_intro(Player& player, Enemy& enemy, std::size_t enemy_idx, std::uint32_t enemy_hit_power) {
	std::print("========================================\n"
		"                 WALKA                  \n"
		"========================================\n\n"
		" Przeciwnik: {}\n"
		" Twoje obrażenia: {} pkt.\n"
		" Obrażenia wroga: {} pkt.\n\n"
		"   [ X ] Rozpocznij walkę\n"
		"   [ E ] Ucieknij z pola walki\n\n"
		"----------------------------------------\n"
		" > ",
		enemy.get_enemy_idx(enemy_idx),
		player.get_hit_power(),
		enemy_hit_power
	);
}

void print_turn_header(std::size_t turn) {
	std::print("========================================\n"
		"              TURA {}               \n"
		"========================================\n\n",
		turn
	);
}

void print_divider(std::size_t before_newlines, std::size_t after_newlines, std::size_t dash_count, char symbol) {
	std::string output{ "" };
	for (std::size_t i{ 0 }; i < before_newlines; ++i) { output += '\n'; }
	for (std::size_t i{ 0 }; i < dash_count; ++i) { output += symbol; }
	for (std::size_t i{ 0 }; i < after_newlines; ++i) { output += '\n'; }

	std::print("{}", output);
}

void print_continue_prompt() { std::print(" Kliknij przycisk [ ENTER ] aby kontynuować"); }