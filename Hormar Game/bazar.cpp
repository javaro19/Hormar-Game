#   include "screen.hpp"
#   include "utils.hpp"
#   include "gameplay.hpp"
#   include "choice.hpp"
#   include "objects.hpp"
#   include "exitcodes.hpp"
#   include "bazar.hpp"

#   include <iostream>
#   include <cstddef>
#   include <print>
#   include <cstdio>
#   include <algorithm>

void bazar_smith(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok{ false };

	do {
		clean();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "       Kowal Borko       \n"
            "===========================\n\n\n"
            "  1. Ostrze\n"
            "  2. Sztylet\n"
            "  0. Powrot\n"
        );

		ok = bazar_smith_choice(player, game, enemy, bprice);
	} while (!ok);
}

bool bazar_smith_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return false;
    }

    input_clean();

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
    size_t ostrze_count{ 0 };

    std::ranges::for_each(player.equipment, [&](auto& slot) {
        if (slot == OSTRZE_ID) {
            ++ostrze_count;
        }
    });

    int choice{};
    clean();

    std::print(
        "===========================\n"
        "          BAZAR       \n"
        "       Kowal Borko       \n"
        "===========================\n"
        "   Ostrze x1 = {} MORA\n"
        "   Posiadasz Ostrze: x{}\n"
        "===========================\n\n\n"
        " Borko: Dam ci {} za sztuke. Ile ich dla mnie masz? : ",
        bprice.OSTRZE,
        ostrze_count,
        bprice.OSTRZE
    );

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    input_clean();

    if (choice > 0 && ostrze_count >= choice) {
        clean();
        size_t removed_count{ 0 };

        for (auto& slot : player.equipment) {
            if (removed_count == choice) {
                break;
            }

            if (slot == OSTRZE_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit{ static_cast<unsigned int>(choice * bprice.OSTRZE) };
        player.mora += profit;

        std::print("- Ostrze x{}\n", choice);
        std::print("\n");
        std::print("+ {} MORA", profit);
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        bazar_smith(player, game, enemy, bprice);
    } else if (choice == 0) {
        clean();
        bazar_smith(player, game, enemy, bprice);
    } else {
        clean();
        std::print(" Borko: Chcesz sprzedac cos, czego nie masz? Nie ze mna te numery!\n");
        wait_s(3);
        bazar_smith_ostrze(player, game, enemy, bprice);
    }

    bazar_smith(player, game, enemy, bprice);
}

void bazar_smith_sztylet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t sztylet_count{ 0 };

    std::ranges::for_each(player.equipment, [&](auto& slot) {
        if (slot == SZTYLET_ID) {
            ++sztylet_count;
        }
    });

    int choice{};
    clean();

    std::print(
        "===========================\n"
        "          BAZAR       \n"
        "       Kowal Borko       \n"
        "===========================\n"
        "   Sztylet x1 = {} MORA\n"
        "   Posiadasz Sztylet: x{}\n"
        "===========================\n\n\n"
        " Borko: Dam ci {} za sztuke. Ile ich dla mnie masz? : ",
        bprice.SZTYLET,
        sztylet_count,
        bprice.SZTYLET
    );

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!\n");
        wait_s(2);
        bazar_smith(player, game, enemy, bprice);
    }

    input_clean();

    if (choice > 0 && sztylet_count >= choice) {
        clean();
        size_t removed_count{ 0 };

        for (auto& slot : player.equipment) {
            if (removed_count == choice) {
                break;
            }

            if (slot == SZTYLET_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit{ static_cast<unsigned int>(choice * bprice.SZTYLET) };
        player.mora += profit;

        std::print("- Sztylet x{}\n", choice);
        std::print("\n");
        std::print("+ {} MORA", profit);
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        bazar_smith(player, game, enemy, bprice);
    } else if (choice == 0) {
        clean();
        bazar_smith(player, game, enemy, bprice);
    } else {
        clean();
        std::print(" Borko: Chcesz sprzedac cos, czego nie masz? Nie ze mna te numery!\n");
        wait_s(3);
        bazar_smith_sztylet(player, game, enemy, bprice);
    }

    bazar_smith(player, game, enemy, bprice);
}

void bazar_wizard(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok{ false };

    do {
        clean();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "        Mag Lahib       \n"
            "===========================\n\n\n"
            "  1. Jad Potwora\n"
            "  2. Amulet Wilka\n"
            "  0. Powrot\n"
        );

        ok = bazar_wizard_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_wizard_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!\n");
        wait_s(2);
        return false;
    }

    input_clean();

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
    size_t jad_potwora_count{ 0 };

    std::ranges::for_each(player.equipment, [&](auto& slot) {
        if (slot == JAD_POTWORA_ID) {
            ++jad_potwora_count;
        }
    });

    int choice{};
    clean();

    std::print(
        "================================\n"
        "          BAZAR       \n"
        "        Mag Lahib       \n"
        "================================\n"
        "   Jad Potwora x1 = {} MORA\n"
        "   Posiadasz Jad Potwora: x{}\n"
        "================================\n\n\n"
        " Lahib: Dam ci {} za fiolke. Ile udalo ci sie ich zebrac? : ",
        bprice.JAD_POTWORA,
        jad_potwora_count,
        bprice.JAD_POTWORA
    );

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!\n");
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    input_clean();

    if (choice > 0 && jad_potwora_count >= choice) {
        clean();
        size_t removed_count{ 0 };

        for (auto& slot : player.equipment) {
            if (removed_count == choice) {
                break;
            }

            if (slot == JAD_POTWORA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit{ static_cast<unsigned int>(choice * bprice.JAD_POTWORA) };
        player.mora += profit;

        std::print("- Jad Potwora x{}\n", choice);
        std::print("\n");
        std::print("+ {} MORA", profit);
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        bazar_wizard(player, game, enemy, bprice);
    } else if (choice == 0) {
        clean();
        bazar_wizard(player, game, enemy, bprice);
    } else {
        clean();
        std::print(" Lahib: Mnie nie oszukasz. Jesli nie masz towaru to idz go poszukaj.\n");
        wait_s(3);
        bazar_wizard_venom(player, game, enemy, bprice);
    }

    bazar_wizard(player, game, enemy, bprice);
}

void bazar_wizard_amulet(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    char choice{};
    int amulet_count{};

    clean();

    std::print(
        "================================\n"
        "          BAZAR       \n"
        "        Mag Lahib       \n"
        "================================\n"
        "   Amulet Wilka x1 = {} MORA\n"
        "   Posiadasz: {} MORA\n"
        "================================\n\n\n"
        " Lahib: W tych amuletach drzemie ogromna moc. Ile ich potrzebujesz? : ",
        bprice.POWER_AMULET,
        player.mora
    );

    if (!(std::cin >> amulet_count)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    input_clean();

    if (amulet_count < 0) {
        clean();
        std::print(" Lahib: Mnie nie oszukasz.\n");
        wait_s(3);
        bazar_wizard_amulet(player, game, enemy, bprice);
    } else if (amulet_count == 0) {
        bazar_wizard(player, game, enemy, bprice);
    }

    int final_cost{ amulet_count * bprice.POWER_AMULET };

    clean();

    std::print(
        "Koszt {} amuletow to: {} MORA\n"
        "Czy na pewno chcesz dokonac zakupu? [Y / N]\n", amulet_count, final_cost);
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_wizard(player, game, enemy, bprice);
    }

    input_clean();

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();
            int final_power{ amulet_count * 5 };
            player.mora -= final_cost;
            player.hit_power += final_power;
            std::print("\n- {} MORA\n", final_cost);
            std::print("\n+ {} pkt. obrazen\n", final_power);
            std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
            get();
            clean();
            bazar_wizard(player, game, enemy, bprice);
        } else {
            clean();
            std::print("  Lahib: Mnie nie oszukasz. Jesli nie masz kasy to nie zawracaj mi czapy.\n");
            wait_s(4);
            bazar_wizard_amulet(player, game, enemy, bprice);
        }
    }

    bazar_wizard(player, game, enemy, bprice);
}

void bazar_tracker(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok{ false };

    do {
        clean();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "   Tropicielka Zireael       \n"
            "===========================\n\n\n"
            "  1. Kolczuga\n"
            "  2. Kusza\n"
            "  0. Powrot\n"
        );

        ok = bazar_tracker_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_tracker_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return false;
    }

    input_clean();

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
    size_t kolczuga_count{ 0 };

    std::ranges::for_each(player.equipment, [&](auto& slot) {
        if (slot == KOLCZUGA_ID) {
            ++kolczuga_count;
        }
    });

    int choice{};
    clean();

    std::print(
        "===========================\n"
        "          BAZAR       \n"
        "   Tropicielka Zireael       \n"
        "===========================\n"
        "   Kolczuga x1 = {} MORA\n"
        "   Posiadasz Kolczuga: x{}\n"
        "===========================\n\n\n"
        " Zireael: Za solidna kolczuge jestem w stanie dac ci {}. Ile jestes w stanie sprzedac? : ",
        bprice.KOLCZUGA, kolczuga_count, bprice.KOLCZUGA
    );

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_tracker(player, game, enemy, bprice);
    }

    input_clean();

    if (choice > 0 && kolczuga_count >= choice) {
        clean();
        size_t removed_count{ 0 };

        for (auto& slot : player.equipment) {
            if (removed_count == choice) {
                break;
            }

            if (slot == KOLCZUGA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit{ static_cast<unsigned int>(choice * bprice.KOLCZUGA) };
        player.mora += profit;

        std::print("- Kolczuga x{}\n", choice);
        std::print("\n+ {} MORA", profit);
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        bazar_tracker(player, game, enemy, bprice);
    } else if (choice == 0) {
        clean();
        bazar_tracker(player, game, enemy, bprice);
    } else {
        clean();
        std::print(" Zireael: Chyba na glowe upadles! Mnie oszukac? Chyba w snach!\n");
        wait_s(3);
        bazar_tracker_kolczuga(player, game, enemy, bprice);
    }

    bazar_tracker(player, game, enemy, bprice);
}

void bazar_tracker_kusza(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    size_t kusza_count{ 0 };

    std::ranges::for_each(player.equipment, [&](auto& slot) {
        if (slot == KUSZA_ID) {
            ++kusza_count;
        }
    });

    int choice{};
    clean();

    std::print(
        "===========================\n"
        "          BAZAR       \n"
        "   Tropicielka Zireael       \n"
        "===========================\n"
        "   Kusza x1 = {} MORA\n"
        "   Posiadasz Kusza: x{}\n"
        "===========================\n\n\n"
        " Zireael: Kusze z Torneg to majstersztyk. {} za jedna to uczciwa cena. Ile jestes w stanie sprzedac? : ",
        bprice.KUSZA, kusza_count, bprice.KUSZA
    );

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_tracker(player, game, enemy, bprice);
    }

    input_clean();

    if (choice > 0 && kusza_count >= choice) {
        clean();
        size_t removed_count{ 0 };

        for (auto& slot : player.equipment) {
            if (removed_count == choice) {
                break;
            }

            if (slot == KUSZA_ID) {
                slot = EMPTY_ID;
                ++removed_count;
            }
        }

        unsigned int profit{ static_cast<unsigned int>(choice * bprice.KUSZA) };
        player.mora += profit;

        std::print("- Kusza x{}\n", choice);
        std::print("\n+ {} MORA", profit);
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        bazar_tracker(player, game, enemy, bprice);
    } else if (choice == 0) {
        clean();
        bazar_tracker(player, game, enemy, bprice);
    } else {
        clean();
        std::println(stderr, " Zireael: Chyba na glowe upadles! Mnie oszukac? Chyba w snach!");
        wait_s(3);
        bazar_tracker_kusza(player, game, enemy, bprice);
    }

    bazar_tracker(player, game, enemy, bprice);
}

void bazar_hustler(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    bool ok{ false };

    do {
        clean();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "     Kanciarz Mietek       \n"
            "===========================\n"
            "   Los x1 = {} MORA\n"
            "   Posiadasz los: x{}\n"
            "===========================\n"
            "   1. Kup los na loterie\n"
            "   2. Wykorzystaj los\n"
            "   0. Powrot\n"
            "================================\n\n\n"
            " Mietek: Bonjour, Monsieur le General! Co Pan sobie zyczy? : ",
            bprice.LOTTERY_TICKET, player.lottery_tickets
        );

        ok = bazar_hustler_choice(player, game, enemy, bprice);
    } while (!ok);
}

bool bazar_hustler_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return false;
    }

    input_clean();

    switch (choice) {
    case 1:
        clean();
        bazar_hustler_buy(player, game, enemy, bprice);
        break;
    case 2:
        clean();
        if (player.lottery_tickets < 1) {
            std::print(" Mietek: Sluchaj no jeno byczku. Jeszcze raz odwalisz taka krzywa akcje a nie bedzie juz tak milo.\n");
            wait_s(4);
            bazar_hustler(player, game, enemy, bprice);
        } else {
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
    char choice{};
    int ticket_count{};

    std::print(
        "===========================\n"
        "          BAZAR       \n"
        "     Kanciarz Mietek       \n"
        "===========================\n"
        "   Los x1 = {} MORA\n"
        "   Posiadasz: {} MORA\n"
        "================================\n\n\n"
        " Mietek: Szefie! Ile losow Ci potrzeba? : ",
        bprice.LOTTERY_TICKET, player.mora
    );
    
    if (!(std::cin >> ticket_count)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_hustler(player, game, enemy, bprice);
    }

    input_clean();

    if (ticket_count == 0) {
        bazar_hustler(player, game, enemy, bprice);
    }

    unsigned int final_cost{ static_cast<unsigned int>(ticket_count * bprice.LOTTERY_TICKET) };

    clean();

    std::print(
        "Koszt {} losow to: {} MORA\n"
        "Czy na pewno chcesz dokonac zakupu? [Y/N]\n", ticket_count, final_cost);
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_hustler(player, game, enemy, bprice);
    }

    input_clean();

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();
            player.mora -= final_cost;
            player.lottery_tickets += ticket_count;
            std::print("\n- {} MORA\n", final_cost);
            std::print("\n+ Los na Loterie x{}\n", ticket_count);
            std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");

            get();
            clean();
            bazar_hustler(player, game, enemy, bprice);
        } else {
            clean();
            std::print(" Mietek: Sluchaj no jeno byczku. Jeszcze raz odwalisz taka krzywa akcje a nie bedzie juz tak milo.\n");
            wait_s(4);
            bazar_hustler(player, game, enemy, bprice);
        }
    }

    bazar_hustler(player, game, enemy, bprice);
}

void bazar_alchemist_potion(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    char choice{};
    int potion_count{};

    clean();

    std::print(
        "=====================================\n"
        "          BAZAR       \n"
        "     Alchemik Ronin       \n"
        "=====================================\n"
        "   Mikstura Zdrowia x1 = {} MORA\n"
        "   Posiadasz: Mikstura Zdrowia x{}\n"
        "   Posiadasz: {} MORA\n"
        "=====================================\n\n\n"
        " Ronin: Ile fiolek tego specyfiku potrzebujesz? : ",
        bprice.HEAL_POTION, player.health_potions, player.mora
    );

    if (!(std::cin >> potion_count)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_alchemist_potion(player, game, enemy, bprice);
    }

    input_clean();

    if (potion_count < 0) {
        clean();
        std::print(" Ronin: Za taka probe oszustwa rzuce na ciebie klatwe!\n");
        wait_s(3);
        bazar_alchemist_potion(player, game, enemy, bprice);
    } else if (potion_count == 0) {
        bazar_menu(player, game, enemy, bprice);
    }

    unsigned int final_cost{ static_cast<unsigned int>(potion_count * bprice.HEAL_POTION) };

    clean();

    std::print(
        "Koszt {} mikstur to: {} MORA\n"
        "Czy na pewno chcesz dokonac zakupu? [Y/N]\n", potion_count, final_cost);
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        bazar_menu(player, game, enemy, bprice);
    }

    input_clean();

    if (choice == 'Y' || choice == 'y') {
        if (player.mora >= final_cost) {
            clean();
            player.mora -= final_cost;
            player.health_potions += potion_count;
            std::print("\n- {} MORA\n", final_cost);
            std::print("\n+ Mikstura Zdrowia x{}\n", potion_count);
            std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
            get();
            clean();
            bazar_menu(player, game, enemy, bprice);
        } else {
            clean();
            std::print(" Ronin: Za taka probe oszustwa rzuce na ciebie klatwe!");
            wait_s(3);
            bazar_menu(player, game, enemy, bprice);
        }
    }

    bazar_menu(player, game, enemy, bprice);
}