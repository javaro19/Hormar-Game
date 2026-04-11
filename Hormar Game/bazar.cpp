#include "screen.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "choice.hpp"
#include "objects.hpp"
#include "exitcodes.hpp"

#include <iostream>

void bazar_smith(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
	bool ok = false;

	do {
		clean();

		std::cout << "===========================\n"
			<< "          BAZAR       \n"
			<< "       Kowal Borko       \n"
			<< "===========================\n\n\n"
			<< "  1. Ostrze\n"
			<< "  2. Sztylet\n"
			<< "  0. Powrot\n";

		ok = bazar_smith_choice(player, game, enemy, bprice);
	} while (!ok);
}

bool bazar_smith_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    switch (choice) {
    case 1:
        clean();
        bazar_smith_ostrze(player, game, enemy, bprice);
        break;
    case 2:
        clean();
        bazar_smith_sztylet(player, game, enemy, bprice);
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_smith_ostrze(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t ostrze_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == OSTRZE_ID) ostrze_count++;
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "       Kowal Borko       \n"
        << "===========================\n"
        << "   Ostrze x1 = " << bprice.OSTRZE << " MORA\n"
        << "   Posiadasz Ostrze: x" << ostrze_count << "\n"
        << "===========================\n\n\n"
        << " Borko: Dam ci " << bprice.OSTRZE << " za sztuke. Ile ich dla mnie masz? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    if (choice > 0 && ostrze_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == OSTRZE_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.OSTRZE;
        player.mora += profit;

        std::cout << "- Ostrze x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Borko: Chcesz sprzedac cos, czego nie masz? Nie ze mna te numery!" << std::endl;
        wait_s(3);
        bazar_smith_ostrze(player, game, enemy, bprice);
    }

    bazar_smith(player, game, enemy, bprice);
}

void bazar_smith_sztylet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t sztylet_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == SZTYLET_ID) sztylet_count++;
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "       Kowal Borko       \n"
        << "===========================\n"
        << "   Sztylet x1 = " << bprice.SZTYLET << " MORA\n"
        << "   Posiadasz Sztylet: x" << sztylet_count << "\n"
        << "===========================\n\n\n"
        << " Borko: Dam ci " << bprice.SZTYLET << " za sztuke. Ile ich dla mnie masz? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    if (choice > 0 && sztylet_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == SZTYLET_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.SZTYLET;
        player.mora += profit;

        std::cout << "- Sztylet x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_smith(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Borko: Chcesz sprzedac cos, czego nie masz? Nie ze mna te numery!" << std::endl;
        wait_s(3);
        bazar_smith_sztylet(player, game, enemy, bprice);
    }

    bazar_smith(player, game, enemy, bprice);
}

void bazar_wizard(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok = false;

    do {
        clean();

        std::cout << "===========================\n"
            << "          BAZAR       \n"
            << "        Mag Lahib       \n"
            << "===========================\n\n\n"
            << "  1. Jad Potwora\n"
            << "  2. Amulet Miecza\n"
            << "  0. Powrot\n";

        ok = bazar_wizard_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_wizard_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    switch (choice) {
    case 1:
        clean();
        bazar_wizard_venom(player, game, enemy, bprice);
        break;
    case 2:
        clean();
        bazar_wizard_amulet(player, game, enemy, bprice);
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_wizard_venom(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t jad_potwora_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == JAD_POTWORA_ID) jad_potwora_count++;
    }

    int choice;
    clean();

    std::cout << "================================\n"
        << "          BAZAR       \n"
        << "        Mag Lahib       \n"
        << "================================\n"
        << "   Jad Potwora x1 = " << bprice. JAD_POTWORA << " MORA\n"
        << "   Posiadasz Jad Potwora: x" << jad_potwora_count << "\n"
        << "================================\n\n\n"
        << " Lahib: Dam ci " << bprice.JAD_POTWORA << " za fiolke. Ile udalo ci sie ich zebrac? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    if (choice > 0 && jad_potwora_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == JAD_POTWORA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.JAD_POTWORA;
        player.mora += profit;

        std::cout << "- Jad Potwora x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_wizard(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_wizard(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Lahib: Mnie nie oszukasz. Jesli nie masz towaru to idz go poszukaj." << std::endl;
        wait_s(3);
        bazar_wizard_venom(player, game, enemy, bprice);
    }

    bazar_wizard(player, game, enemy, bprice);
}

void bazar_wizard_amulet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    char choice;
    int amulet_count;
    int final_cost = 0;
    int final_power = 0;

    clean();

    std::cout << "================================\n"
        << "          BAZAR       \n"
        << "        Mag Lahib       \n"
        << "================================\n"
        << "   Amulet Miecza x1 = " << bprice.POWER_AMULET << " MORA\n"
        << "   Posiadasz: " << player.mora << " MORA" << "\n"
        << "================================\n\n\n"
        << " Lahib: W tych amuletach drzemie ogromna moc. Ile ich potrzebujesz? : ";

    if (!(std::cin >> amulet_count)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    if (amulet_count < 0) {
        clean();
        std::cout << " Lahib: Mnie nie oszukasz." << std::endl;
        wait_s(3);
        bazar_wizard_amulet(player, game, enemy, bprice);
    }
    else if (amulet_count == 0) {
        bazar_wizard(player, game, enemy, bprice);
    }

    final_cost = amulet_count * bprice.POWER_AMULET;

    clean();

    std::cout << "Koszt " << amulet_count << " amuletow to: " << final_cost << " MORA\n"
        << "Czy na pewno chcesz dokonac zakupu? [Y / N]" << std::endl;
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();

            final_power = amulet_count * 5;
            player.mora -= final_cost;
            player.hit_power += final_power;

            std::cout << "\n- " << final_cost << " MORA" << std::endl;
            std::cout << "\n";
            std::cout << "+ " << final_power << " pkt. obrazen" << std::endl;

            std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

            input_clean();

            std::cin.get();

            clean();

            bazar_wizard(player, game, enemy, bprice);
        }
        else {
            clean();
            std::cout << "  Lahib: Mnie nie oszukasz. Jesli nie masz kasy to nie zawracaj mi czapy." << std::endl;
            wait_s(4);
            bazar_wizard_amulet(player, game, enemy, bprice);
        }
    }

    bazar_wizard(player, game, enemy, bprice);
}

void bazar_tracker(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok = false;

    do {
        clean();

        std::cout << "===========================\n"
            << "          BAZAR       \n"
            << "   Tropicielka Zireael       \n"
            << "===========================\n\n\n"
            << "  1. Kolczuga\n"
            << "  2. Kusza\n"
            << "  0. Powrot\n";

        ok = bazar_tracker_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_tracker_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    switch (choice) {
    case 1:
        clean();
        bazar_tracker_kolczuga(player, game, enemy, bprice);
        break;
    case 2:
        clean();
        bazar_tracker_kusza(player, game, enemy, bprice);
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_tracker_kolczuga(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t kolczuga_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == KOLCZUGA_ID) kolczuga_count++;
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "   Tropicielka Zireael       \n"
        << "===========================\n"
        << "   Kolczuga x1 = " << bprice.KOLCZUGA << " MORA\n"
        << "   Posiadasz Kolczuga: x" << kolczuga_count << "\n"
        << "===========================\n\n\n"
        << " Zireael: Za solidna kolczuge jestem w stanie dac ci " << bprice.KOLCZUGA << ". Ile jestes w stanie sprzedac? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_tracker(player, game, enemy, bprice);
    }

    if (choice > 0 && kolczuga_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == KOLCZUGA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.KOLCZUGA;
        player.mora += profit;

        std::cout << "- Kolczuga x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_tracker(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_tracker(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Zireael: Chyba na glowe upadles! Mnie oszukac? Chyba w snach!" << std::endl;
        wait_s(3);
        bazar_tracker_kolczuga(player, game, enemy, bprice);
    }

    bazar_tracker(player, game, enemy, bprice);
}

void bazar_tracker_kusza(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t kusza_count = 0;

    for (auto& slot : player.equipment) {
        if (slot == KUSZA_ID) kusza_count++;
    }

    int choice;
    clean();

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "   Tropicielka Zireael       \n"
        << "===========================\n"
        << "   Kusza x1 = " << bprice.KUSZA << " MORA\n"
        << "   Posiadasz Kusza: x" << kusza_count << "\n"
        << "===========================\n\n\n"
        << " Zireael: Kusze z Torneg to majstersztyk. " << bprice.KUSZA << " za jedna to uczciwa cena. Ile jestes w stanie sprzedac? : ";

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_tracker(player, game, enemy, bprice);
    }

    if (choice > 0 && kusza_count >= choice) {
        clean();
        size_t removed_count = 0;

        for (auto& slot : player.equipment) {
            if (removed_count == choice) break;

            if (slot == KUSZA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit = choice * bprice.KUSZA;
        player.mora += profit;

        std::cout << "- Kusza x" << choice << std::endl;
        std::cout << "\n";
        std::cout << "+ " << profit << " MORA";
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        input_clean();
        std::cin.get();
        clean();
        bazar_tracker(player, game, enemy, bprice);
    }
    else if (choice == 0) {
        clean();
        bazar_tracker(player, game, enemy, bprice);
    }
    else {
        clean();
        std::cout << " Zireael: Chyba na glowe upadles! Mnie oszukac? Chyba w snach!" << std::endl;
        wait_s(3);
        bazar_tracker_kusza(player, game, enemy, bprice);
    }

    bazar_tracker(player, game, enemy, bprice);
}

void bazar_hustler(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok = false;

    do {
        clean();

        std::cout << "===========================\n"
            << "          BAZAR       \n"
            << "     Kanciarz Mietek       \n"
            << "===========================\n"
            << "   Los x1 = " << bprice.LOTTERY_TICKET << " MORA\n"
            << "   Posiadasz los: x" << player.lottery_tickets << "\n"
            << "===========================\n"
            << "   1. Kup los na loterie\n"
            << "   2. Wykorzystaj los\n"
            << "   0. Powrot\n"
            << "================================\n\n\n"
            << " Mietek: Bonjour, Monsieur le General! Co Pan sobie zyczy? : ";

        ok = bazar_hustler_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_hustler_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    switch (choice) {
    case 1:
        clean();
        bazar_hustler_buy(player, game, enemy, bprice);
        break;
    case 2:
        clean();
        if (player.lottery_tickets < 1) {
            std::cout << " Mietek: Sluchaj no jeno byczku. Jeszcze raz odwalisz taka krzywa akcje a nie bedzie juz tak milo." << std::endl;
            wait_s(4);
            bazar_hustler(player, game, enemy, bprice);
        }
        else {
            lottery_system(player, game, enemy, bprice);
        }
        break;
    case 0:
        clean();
        bazar_menu(player, game, enemy, bprice);
        break;
    default:
        clean();
        return false;
    }

    return true;
}

void bazar_hustler_buy(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    clean();
    char choice;
    int ticket_count;
    unsigned int final_cost = 0;

    std::cout << "===========================\n"
        << "          BAZAR       \n"
        << "     Kanciarz Mietek       \n"
        << "===========================\n"
        << "   Los x1 = " << bprice.LOTTERY_TICKET << " MORA\n"
        << "   Posiadasz: " << player.mora << " MORA" << "\n"
        << "================================\n\n\n"
        << " Mietek: Szefie! Ile losow Ci potrzeba? : ";
    
    if (!(std::cin >> ticket_count)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_hustler(player, game, enemy, bprice);
    }

    if (ticket_count == 0) {
        bazar_hustler(player, game, enemy, bprice);
    }

    final_cost = ticket_count * bprice.LOTTERY_TICKET;

    clean();

    std::cout << "Koszt " << ticket_count << " losow to: " << final_cost << " MORA\n"
        << "Czy na pewno chcesz dokonac zakupu? [Y / N]" << std::endl;
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_hustler(player, game, enemy, bprice);
    }

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();

            player.mora -= final_cost;
            player.lottery_tickets += ticket_count;

            std::cout << "\n- " << final_cost << " MORA" << std::endl;
            std::cout << "\n";
            std::cout << "+ Los na Loterie x" << ticket_count << std::endl;

            std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

            input_clean();

            std::cin.get();

            clean();

            bazar_hustler(player, game, enemy, bprice);
        }
        else {
            clean();
            std::cout << " Mietek: Sluchaj no jeno byczku. Jeszcze raz odwalisz taka krzywa akcje a nie bedzie juz tak milo." << std::endl;
            wait_s(4);
            bazar_hustler(player, game, enemy, bprice);
        }
    }

    bazar_hustler(player, game, enemy, bprice);
}

void bazar_alchemist_potion(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    char choice;
    int potion_count;
    int final_cost = 0;

    clean();

    std::cout << "=====================================\n"
        << "          BAZAR       \n"
        << "     Alchemik Ronin       \n"
        << "=====================================\n"
        << "   Mikstura Zdrowia x1 = " << bprice.HEAL_POTION << " MORA\n"
        << "   Posiadasz: Mikstura Zdrowia x" << player.health_potions << "\n"
        << "   Posiadasz: " << player.mora << " MORA\n"
        << "=====================================\n\n\n"
        << " Ronin: Ile fiolek tego specyfiku potrzebujesz? : ";

    if (!(std::cin >> potion_count)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_alchemist_potion(player, game, enemy, bprice);
    }

    if (potion_count < 0) {
        clean();
        std::cout << " Ronin: Za taka probe oszustwa rzuce na ciebie klatwe!" << std::endl;
        wait_s(3);
        bazar_alchemist_potion(player, game, enemy, bprice);
    }
    else if (potion_count == 0) {
        bazar_menu(player, game, enemy, bprice);
    }

    final_cost = potion_count * bprice.HEAL_POTION;

    clean();

    std::cout << "Koszt " << potion_count << " mikstur to: " << final_cost << " MORA\n"
        << "Czy na pewno chcesz dokonac zakupu? [Y / N]" << std::endl;
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        bazar_menu(player, game, enemy, bprice);
    }

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();

            player.mora -= final_cost;
            player.health_potions += potion_count;

            std::cout << "\n- " << final_cost << " MORA" << std::endl;
            std::cout << "\n";
            std::cout << "+ Mikstura Zdrowia x" << potion_count << std::endl;

            std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

            input_clean();

            std::cin.get();

            clean();

            bazar_menu(player, game, enemy, bprice);
        }
        else {
            clean();
            std::cout << " Ronin: Za taka probe oszustwa rzuce na ciebie klatwe!" << std::endl;
            wait_s(3);
            bazar_menu(player, game, enemy, bprice);
        }
    }

    bazar_menu(player, game, enemy, bprice);
}