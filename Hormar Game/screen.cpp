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

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	std::string header_game_name{ static_cast<std::string>(game.NAME[0]) };
	to_upper(header_game_name);

	while (true) {
		console_clear();

		std::print(
			"===========================\n"
			"       {}\n"
			"===========================\n\n"
			"  Postac: {}\n"
			"  Akt: {} / 4\n"
			"  Mora: {}\n"
			"  Poziom postaci: {}\n"
			"  HP: {} / 100\n\n"
			"===========================\n\n\n"
			"  1. Walka\n"
			"  2. Apteczka\n"
			"  3. Ekwipunek\n"
			"  4. Bazar\n"
			"  5. Statystyki\n"
			"  0. Wyjście\n",
			header_game_name,
			player.nickname,
			game.chapter,
			player.mora,
			player.lvl,
			player.hp
		);

		menu_choice(player, game, enemy, bprice);
	}
}

void loading_screen_s(int s) {
	std::println(" L O A D I N G");
	std::print("[ ");

	for (size_t i{ 0 }; i < 10; ++i) {
		std::print(".");
		std::fflush(stdout);
		wait_s(s);
	}

	std::print(" ]");
}

void loading_screen_ms(int ms) {
	std::println(" L O A D I N G");
	std::print("[ ");

	for (size_t i{ 0 }; i < 10; ++i) {
		std::print(".");
		std::fflush(stdout);
		wait_ms(ms);
	}

	std::print(" ]");
}

void welcome_screen(Game& game) {
	console_clear();
	std::string space{ " " };

	std::ranges::for_each(game.NAME[1], [&](char c) {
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

	if (player.gender == Gender::FEMALE) {
		text1 = "Pewnego razu " + player.nickname + ", najlepsza wojowniczka królestwa,\ndostała zadanie od dowódcy: zabić smoka zwanego Kribblerem,\nktóry terroryzował pobliskie wioski.\nZadanie było ekstremalnie niebezpieczne,\nale ona nie zawahała się ani przez chwilę.";

		text2 = "Dzielna łowczyni bez zbędnego wahania wyruszyła w drogę.\nPierwszym przystankiem był zagajnik Ghuli,\ngdzieś na południe od miasta zwanego Torneg.\nPrzy dobrych wiatrach podróż powinna trwać nie dłużej niż dwa tygodnie.";

		text3 = "W trakcie wyprawy napotkała ona jednak wiele niebezpieczeństw.\nBy pokonać Kribblera, musiała stawić im czola.\nLos miał jednak co do niej inne plany...";
	} else {
		text1 = "Pewnego razu " + player.nickname + ", najlepszy wojownik królestwa,\ndostał zadanie od dowódcy: zabić smoka zwanego Kribblerem,\nktóry terroryzował pobliskie wioski.\nZadanie było ekstremalnie niebezpieczne,\nale on nie zawahał się ani przez chwilę.";

		text2 = "Dzielny łowca bez zbędnego wahania wyruszył w drogę.\nPierwszym przystankiem był zagajnik Ghuli,\ngdzieś na południe od miasta zwanego Torneg.\nPrzy dobrych wiatrach podróż powinna trwać nie dłużej niż dwa tygodnie.";

		text3 = "W trakcie wyprawy napotkał on jednak wiele niebezpieczeństw.\nBy pokonać Kribblera, musiał stawić im czola.\nLos miał jednak co do niego inne plany...";
	}

	std::string text4{ "Gra " + static_cast<std::string>(game.NAME[0]) + " opiera się na klasycznym systemie RPG.\nProducentem i wydawcą jest studio " + static_cast<std::string>(game.STUDIO) + "\nWszelkie prawa zastrzeżone." };

	std::string text5{ "Powodzenia, " + player.nickname + "!" };

	unsigned int load_time_1{ static_cast<unsigned int>(irandom(65, 85)) };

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

	std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontynuować\n");

	get();

	console_clear();

	loading_screen_ms(load_time_1);

	wait_s(3);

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

	wait_s(1);

	white_line(4);

	loading_screen_s(1);

	wait_s(3);

	console_clear();
}

void game_over_screen(Player& player, Game& game) {
	console_clear();

	std::string text1{}, text2{}, text3{};

	if (player.gender == Gender::FEMALE) {
		text1 = "Mimo że " + player.nickname + " poległa podczas swojej\nbohaterskiej wędrówki, jej odwaga pozostanie w pamięci.\nKrólestwo opłakuje swoją najlepszą wojowniczkę.";

		text2 = "Kribbler, smok z piekła rodem, odebrał jej życie.\nAle legenda o dzielnej łowczyni potworów nigdy nie zginie.";

		text3 = "Wioski, które miała chronić, wspominają ją z szacunkiem.\n" + player.nickname + " stała się symbolem odwagi, nawet w śmierci.\nKrólestwo nigdy o niej nie zapomni.";
	} else {
		text1 = "Mimo że " + player.nickname + " poległ podczas swojej\nbohaterskiej wędrówki, jego odwaga pozostanie w pamięci.\nKrólestwo opłakuje swojego najlepszego wojownika.";

		text2 = "Kribbler, smok z piekła rodem, odebrał mu życie.\nAle legenda o dzielnym łowcy potworów nigdy nie zginie.";

		text3 = "Wioski, które miał chronić, wspominają go z szacunkiem.\n" + player.nickname + " stał się symbolem odwagi, nawet w śmierci.\nKrólestwo nigdy o nim nie zapomni.";
	}

	std::string text4{ "Dziękujemy za grę w " + static_cast<std::string>(game.NAME[0]) + ".\nCałe studio " + static_cast<std::string>(game.STUDIO) + " docenia Twoją odwagę i poświęcenie dla królestwa!" };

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

	std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontynuować\n");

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

	size_t sztylet_count{ 0 },
		kusza_count{ 0 },
		jad_potwora_count{ 0 },
		kolczuga_count{ 0 },
		ostrze_count{ 0 };

	std::ranges::for_each(player.equipment, [&](auto& slot) {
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
		"===========================\n"
		"        EKWIPUNEK     \n"
		"===========================\n\n"
		"  Mikstura zdrowia: x{}\n"
		"  Los na loterie: x{}\n"
		"  Sztylet: x{}\n"
		"  Kusza: x{}\n"
		"  Jad Potwora: x{}\n"
		"  Kolczuga: x{}\n"
		"  Ostrze: x{}\n\n"
		"===========================\n\n\n\n"
		"Kliknij przycisk [ ENTER ] aby wrócić\n",
		player.health_potions,
		player.lottery_tickets,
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
	player.power_score = static_cast<double>(player.hit_power) * static_cast<double>(player.hit_power) / (static_cast<double>(player.max_hp) + 50.0);

	std::print(
		"=====================================\n"
		"         STATYSTYKI     \n"
		"=====================================\n\n"
		"  Nick: {}\n"
		"  Akt: {}\n"
		"  Mora: {}\n"
		"  Poziom postaci: {}\n"
		"  Punkty doświadczenia: {}\n"
		"  HP: {} / 100\n"
		"  Moc uderzenia: {}\n"
		"  Wskaźnik mocy: {:.2f}\n"
		"  Rozegrane walki: {}\n"
		"  Wygrane walki: {}\n"
		"  Zremisowane walki: {}\n"
		"  Porzucone walki: {}\n"
		"  Użyte mikstury leczenia: {}\n\n"
		"=====================================\n\n\n\n"
		"Kliknij przycisk [ ENTER ] aby wrócić\n",
		player.nickname,
		game.chapter,
		player.mora,
		player.lvl,
		player.exp,
		player.hp,
		player.hit_power,
		player.power_score,
		player.matches,
		player.wins,
		player.draws,
		player.escape,
		player.heal
	);

	get();

	return;
}

void healing_menu(Player& player) {
	while (true) {
		console_clear();

		std::print(
			"===========================\n"
			"        APTECZKA     \n"
			"===========================\n\n"
			"  HP: {} / 100\n"
			"  Mikstura zdrowia: x{}\n\n"
			"===========================\n\n\n"
			"  1. Użyj mikstury\n"
			"  2. Powrót\n",
			player.hp,
			player.health_potions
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
			"===========================\n"
			"          BAZAR       \n"
			"===========================\n\n\n"
			"  1. Kowal Borko\n"
			"  2. Mag Lahib\n"
			"  3. Tropicielka Zireael\n"
			"  4. Kanciarz Mietek\n"
			"  5. Alchemik Ronin\n"
			"  0. Powrót\n"
		);

		if (bazar_choice(player, bprice)) {
			return;
		}
	}
}

void chapter2_history(Player& player, Game& game) {
	console_clear();

	std::string text1{ "Po krwawych starciach " + player.nickname + " przedral sie przez szpony ghuli,\nktorych wycie wciaz dzwieczalo mu w uszach.\nLecz przed nim czekalo cos gorszego:\nCmentarzysko Szerpow, ziemia przeklęta,\ngdzie kosci dawno poleglych wojownikow\nposwiecaly sie wsciekloscia na kazdego, kto odwazyl sie tam wkroczyc." };
	
	std::string text2{ "Droga przez zagajnik Ghuli zostawila na nim swoj znak.\nGdzies w mroku walki " + player.nickname + " zgubil swoje wilcze amulety,\nrelikwie, ktore dotychczas darzyly go sila niezachwianego drapieznika.\nCzul, jak moc odplywa z jego zyl,\nslabszy niz kiedykolwiek wczesniej na tej przeklętej wyprawie." };
	
	std::string text3{ "Na skraju cmentarzyska natknal sie na cos, co przyprawilo go o ciarki:\nszczatki dwudziestu wojownikow, dawno rozszarpanych przez czas i bestie,\nktorzy niegdys ruszyli z ta sama, przeklęta misja - zabic Kribblera.\nWyruszyli, gdy potwor ledwie szturmowal pierwsza z siedmiu wiosek.\nTeraz, gdy plomienie pochlanialy juz siodma i ostatnia,\nich kosci lezaly w cichym ostrzezeniu, niemym swiadectwem porazki." };
	
	std::string text4{ "Z ich zgnilych sakw " + player.nickname + " wyrwal szesc mikstur zdrowia\noraz tysiac dwiescie MORY, zlote monety przesiaknięte smrodem smierci.\nWiedzial jednak, ze czas sie wyczerpuje:\nostatnia wioska plonela coraz jasniej na horyzoncie,\na kazdy oddech, ktory tracil tutaj, mogl byc tym, ktory zdecyduje o jej zagladzie." };

	unsigned int load_time_1{ static_cast<unsigned int>(irandom(65, 85)) };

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

	wait_s(2);

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	white_line(4);

	wait_s(1);

	std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontynuować\n");

	get();

	console_clear();

	loading_screen_ms(load_time_1);

	wait_s(3);

	console_clear();
}