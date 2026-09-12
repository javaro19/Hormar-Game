#	include "screen.hpp"
#	include "utils.hpp"
#	include "gameplay.hpp"
#	include "choice.hpp"
#	include "exitcodes.hpp"
#	include "objects.hpp"

#	include <string>
#	include <cstdlib>
#	include <print>
#	include <cstdio>
#	include <cstddef>
#	include <algorithm>

void game_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok{ false };
	std::string header_game_name{ static_cast<std::string>(game.NAME[0]) };
	to_upper(header_game_name);

	do {
		clean();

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
			"  0. Wyjscie\n",
			header_game_name,
			player.nickname,
			game.chapter,
			player.mora,
			player.lvl,
			player.hp
		);

		ok = menu_choice(player, game, enemy, bprice);

	} while (!ok);
}

void loading_screen_s(int dot) {
	std::println(" L O A D I N G");
	std::print("[ ");

	for (size_t i{ 0 }; i < 10; ++i) {
		std::print(".");
		std::fflush(stdout);
		wait_s(dot);
	}

	std::print(" ]");
}

void loading_screen_ms(int dot) {
	std::println(" L O A D I N G");
	std::print("[ ");

	for (size_t i{ 0 }; i < 10; ++i) {
		std::print(".");
		std::fflush(stdout);
		wait_ms(dot);
	}

	std::print(" ]");
}

void welcome_screen(Game& game) {
	clean();
	std::string space{ " " };

	std::ranges::for_each(game.NAME[1], [&](char c) {
		std::println("{}{}", space, c);
		space += " ";
		wait_ms(350);
	});

	wait_s(3);

	clean();
}

void start_history(Player& player, Game& game) {
	clean();

	std::string text1{ "Pewnego razu " + player.nickname + ", najlepszy wojownik krolestwa,\ndostal zadanie od dowodcy: zabic smoka zwanego Kribblerem,\nktory terroryzowal pobliskie wioski.\nZadanie bylo ekstremalnie niebezpieczne,\nale on nie zawahal sie ani przez chwile." };

	std::string text2{ "Dzielny lowca bez zbednego wahania wyruszyl w droge.\nPierwszym przystankiem byl zagajnik Ghuli,\ngdzies na poludnie od miasta zwanego Torneg.\nPrzy dobrych wiatrach podroz powinna trwac nie wiecej niz dwa tygodnie." };

	std::string text3{ "W trakcie wyprawy napotkal on jednak wiele niebezpieczenstw.\nBy pokonac Kribblera, musial stawic im czola.\nLos mial jednak co do niego inne plany..." };

	std::string text4{ "Gra " + static_cast<std::string>(game.NAME[0]) + " opiera sie na klasycznym systemie RPG.\nProducentem i wydawca jest studio " + static_cast<std::string>(game.STUDIO) + "\nWszelkie prawa zastrzezone." };

	std::string text5{ "Powodzenia, " + player.nickname + "!" };

	int load_time_1{ irandom(65, 85) };

	std::ranges::for_each(text1, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text2, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text3, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(1);

	std::print("\n\n\nKliknij dowolny przycisk aby kontunuowac\n\n\n\n");

	get();

	clean();

	loading_screen_ms(load_time_1);

	wait_s(3);

	clean();

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	wait_s(4);

	clean();

	std::ranges::for_each(text5, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(65);
	});

	wait_s(1);

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	loading_screen_s(1);

	wait_s(3);

	clean();
}

void game_over_screen(Player& player, Game& game) {
	clean();

	std::string text1{ "Mimo ze " + player.nickname + " polegl podczas swojej\nbohaterskiej wedrowki, jego odwaga pozostanie w pamieci.\nKrolestwo oplakuje swojego najlepszego wojownika." };

	std::string text2{ "Kribbler, smok z piekla rodem, odebral mu zycie.\nAle legenda o dzielnym lowcy potworow nigdy nie zginie." };

	std::string text3{ "Wioski, ktore mial chronic, wspominaja go z szacunkiem.\n" + player.nickname + " stal sie symbolem odwagi, nawet w smierci.\nKrolestwo nigdy o nim nie zapomni." };

	std::string text4{ "Dziekujemy za gre w " + static_cast<std::string>(game.NAME[0]) + ".\nCale studio " + static_cast<std::string>(game.STUDIO) + " docenia Twoja odwage i poswiecenie dla krolestwa!" };

	std::ranges::for_each(text1, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text2, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text3, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	wait_s(1);

	std::print("\n\n\nKliknij dowolny przycisk aby kontunuowac\n\n\n\n");

	get();

	clean();

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	std::println();

	exit(OK);
}

void equipment(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	clean();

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
		"Kliknij dowolny przycisk aby wrocic\n",
		player.health_potions,
		player.lottery_tickets,
		sztylet_count,
		kusza_count,
		jad_potwora_count,
		kolczuga_count,
		ostrze_count
	);

	get();

	game_menu(player, game, enemy, bprice);
}

void stats(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	player.power_score = static_cast<double>(player.hit_power) * static_cast<double>(player.hit_power) / (static_cast<double>(player.max_hp) + 50.0);

	std::print(
		"=====================================\n"
		"         STATYSTYKI     \n"
		"=====================================\n\n"
		"  Nick: {}\n"
		"  Akt: {}\n"
		"  Mora: {}\n"
		"  Poziom postaci: {}\n"
		"  Punkty doswiadczenia: {}\n"
		"  HP: {} / 100\n"
		"  Moc uderzenia: {}\n"
		"  Wskaznik mocy: {:.2f}\n"
		"  Rozegrane walki: {}\n"
		"  Wygrane walki: {}\n"
		"  Zremisowane walki: {}\n"
		"  Porzucone walki: {}\n"
		"  Uzyte mikstury leczace: {}\n\n"
		"=====================================\n\n\n\n"
		"Kliknij dowolny przycisk aby wrocic\n",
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

	game_menu(player, game, enemy, bprice);
}

void healing_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok{ false };

	do {
		clean();

		std::print(
			"===========================\n"
			"        APTECZKA     \n"
			"===========================\n\n"
			"  HP: {} / 100\n"
			"  Mikstura zdrowia: x{}\n\n"
			"===========================\n\n\n"
			"  1. Uzyj mikstury\n"
			"  2. Powrot\n",
			player.hp,
			player.health_potions
		);

		ok = healing_choice(player, game, enemy, bprice);

	} while (!ok);
}

void bazar_menu(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok{ false };

	do {
		clean();

		std::print(
			"===========================\n"
			"          BAZAR       \n"
			"===========================\n\n\n"
			"  1. Kowal Borko\n"
			"  2. Mag Lahib\n"
			"  3. Tropicielka Zireael\n"
			"  4. Kanciarz Mietek\n"
			"  5. Alchemik Ronin\n"
			"  0. Powrot\n"
		);

		ok = bazar_choice(player, game, enemy, bprice);

	} while (!ok);
}

void chapter2_history(Player& player, Game& game) {
	clean();

	std::string text1{ "Po krwawych starciach " + player.nickname + " przedral sie przez szpony ghuli,\nktorych wycie wciaz dzwieczalo mu w uszach.\nLecz przed nim czekalo cos gorszego:\nCmentarzysko Szerpow, ziemia przeklęta,\ngdzie kosci dawno poleglych wojownikow\nposwiecaly sie wsciekloscia na kazdego, kto odwazyl sie tam wkroczyc." };
	
	std::string text2{ "Droga przez zagajnik Ghuli zostawila na nim swoj znak.\nGdzies w mroku walki " + player.nickname + " zgubil swoje wilcze amulety,\nrelikwie, ktore dotychczas darzyly go sila niezachwianego drapieznika.\nCzul, jak moc odplywa z jego zyl,\nslabszy niz kiedykolwiek wczesniej na tej przeklętej wyprawie." };
	
	std::string text3{ "Na skraju cmentarzyska natknal sie na cos, co przyprawilo go o ciarki:\nszczatki dwudziestu wojownikow, dawno rozszarpanych przez czas i bestie,\nktorzy niegdys ruszyli z ta sama, przeklęta misja - zabic Kribblera.\nWyruszyli, gdy potwor ledwie szturmowal pierwsza z siedmiu wiosek.\nTeraz, gdy plomienie pochlanialy juz siodma i ostatnia,\nich kosci lezaly w cichym ostrzezeniu, niemym swiadectwem porazki." };
	
	std::string text4{ "Z ich zgnilych sakw " + player.nickname + " wyrwal szesc mikstur zdrowia\noraz tysiac dwiescie mory, zlote monety przesiaknięte smrodem smierci.\nWiedzial jednak, ze czas sie wyczerpuje:\nostatnia wioska plonela coraz jasniej na horyzoncie,\na kazdy oddech, ktory tracil tutaj, mogl byc tym, ktory zdecyduje o jej zagladzie." };

	int load_time_1{ irandom(65, 85) };

	std::ranges::for_each(text1, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text2, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text3, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(2);

	std::ranges::for_each(text4, [](char c) {
		std::print("{}", c);
		std::fflush(stdout);
		wait_ms(50);
	});

	for (size_t i{ 0 }; i <= 3; ++i) {
		std::println();
	}

	wait_s(1);

	std::print("\n\n\nKliknij dowolny przycisk aby kontunuowac\n\n\n\n");

	get();

	clean();

	loading_screen_ms(load_time_1);

	wait_s(3);

	clean();
}