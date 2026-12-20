// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "bazar.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "objects.hpp"
#include "screen.hpp"

#include <iostream>
#include <cstddef>
#include <print>
#include <cstdio>
#include <algorithm>
#include <cstdint>

void bazar_smith(Player& player) {
    while(true) {
		console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "              Kowal Borko");
        print_divider(1, 2, 40, '=');
        std::print("  1. Ostrze\n"
            "  2. Sztylet\n"
            "  0. Powrót");
        print_divider(2, 1, 40);
        std::print(" > ");

        if (bazar_smith_choice(player)) {
            return;
        }
	}
}

[[nodiscard]] bool bazar_smith_choice(Player& player) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    clear_all();

    switch (choice) {
    case 1:
        bazar_smith_ostrze(player);
        return false;
    case 2:
        bazar_smith_sztylet(player);
        return false;
    case 0:
        return true;
    default:
        return false;
    }

    return false;
}

void bazar_smith_ostrze(Player& player) {
    while (true) {
        std::size_t ostrze_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == OSTRZE_ID) {
                ++ostrze_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "              Kowal Borko");
        print_divider(1, 2, 40, '=');
        std::print("   Ostrze x1 = {} MORA\n"
            "   Posiadasz Ostrze: x{}", BazarPrice::OSTRZE, ostrze_count);
        print_divider(2, 1, 40);
        std::print(" Borko: Dam ci {} za sztuke. Ile ich dla mnie masz? : ", BazarPrice::OSTRZE);

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice > 0 && ostrze_count >= static_cast<std::size_t>(choice)) {
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(OSTRZE_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
                return;
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * BazarPrice::OSTRZE };
            player.add_mora(profit);

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "              Kowal Borko");
            print_divider(1, 2, 40, '=');
            std::print("  - Ostrze x{}\n\n"
                "  + {} MORA", count, profit);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            console_clear();
            return;
        } else if (choice == 0) {
            return;
        } else {
            std::print(" Borko: Chcesz sprzedać coś, czego nie masz? Nie ze mną te numery!\n");
            wait_s(3);
        }
    }
}

void bazar_smith_sztylet(Player& player) {
    while (true) {
        std::size_t sztylet_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == SZTYLET_ID) {
                ++sztylet_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "              Kowal Borko");
        print_divider(1, 2, 40, '=');
        std::print("   Sztylet x1 = {} MORA\n"
            "   Posiadasz Sztylet: x{}", BazarPrice::SZTYLET, sztylet_count);
        print_divider(2, 1, 40);
        std::print(" Borko: Dam ci {} za sztukę. Ile ich dla mnie masz? : ", BazarPrice::SZTYLET);

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice > 0 && sztylet_count >= static_cast<std::size_t>(choice)) {
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(SZTYLET_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
                return;
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * BazarPrice::SZTYLET };
            player.add_mora(profit);

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "              Kowal Borko");
            print_divider(1, 2, 40, '=');
            std::print("  - Sztylet x{}\n\n"
                "  + {} MORA", count, profit);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            console_clear();
            return;
        } else if (choice == 0) {
            return;
        } else {
            std::print(" Borko: Chcesz sprzedać coś, czego nie masz? Nie ze mną te numery!\n");
            wait_s(3);
        } 
    }
}

void bazar_wizard(Player& player) {
    while(true) {
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "               Mag Lahib");
        print_divider(1, 2, 40, '=');
        std::print("  1. Jad potwora\n"
            "  2. Esencja Furii\n"
            "  0. Powrót");
        print_divider(2, 1, 40);
        std::print(" > ");

        if (bazar_wizard_choice(player)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_wizard_choice(Player& player) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    clear_all();

    switch (choice) {
    case 1:
        bazar_wizard_venom(player);
        return false;
    case 2:
        bazar_wizard_essence(player);
        return false;
    case 0:
        return true;
    default:
        return false;
    }

    return false;
}

void bazar_wizard_venom(Player& player) {
    while (true) {
        std::size_t jad_potwora_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == JAD_POTWORA_ID) {
                ++jad_potwora_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "               Mag Lahib");
        print_divider(1, 2, 40, '=');
        std::print("   Jad Potwora x1 = {} MORA\n"
            "   Posiadasz Jad Potwora: x{}", BazarPrice::JAD_POTWORA, jad_potwora_count);
        print_divider(2, 1, 40);
        std::print(" Lahib: Dam ci {} za fiolkę. Ile udało ci sie ich zebrać? : ", BazarPrice::JAD_POTWORA);
        
        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice > 0 && jad_potwora_count >= static_cast<std::size_t>(choice)) {
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(JAD_POTWORA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * BazarPrice::JAD_POTWORA };
            player.add_mora(profit);

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "               Mag Lahib");
            print_divider(1, 2, 40, '=');
            std::print("  - Jad Potwora x{}\n\n"
                "  + {} MORA", count, profit);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            console_clear();
            return;
        } else if (choice == 0) {
            return;
        } else {
            std::print(" Lahib: Mnie nie oszukasz. Jeśli nie masz towaru to idź go poszukaj.\n");
            wait_s(3);
        }
    }
}

void bazar_wizard_essence(Player& player) {
    while (true) {
        std::int32_t essence_count{};

        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "               Mag Lahib");
        print_divider(1, 2, 40, '=');
        std::print("   Esencja Furii x1 = {} MORA\n"
            "   Posiadasz: {} MORA", BazarPrice::FURY_ESSENCE, player.get_mora());
        print_divider(2, 1, 40);
        std::print(" Lahib: W tej esencji drzemie ogromna moc. Ile jej potrzebujesz? : ");

        show_console_cursor();
        if (!(std::cin >> essence_count)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (essence_count < 0) {
            console_clear();
            std::print(" Lahib: Mnie nie oszukasz.\n");
            wait_s(3);
            continue;
        } else if (essence_count == 0) {
            return;
        }

        const auto cost{ static_cast<std::uint64_t>(essence_count) * BazarPrice::FURY_ESSENCE };

        if (cost > player.get_mora()) {
            console_clear();
            std::print("  Lahib: Mnie nie oszukasz. Jeśli nie masz kasy to nie zawracaj mi czapy.\n");
            wait_s(4);
            continue;
        }

        const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

        console_clear();

        char choice{};

        print_divider(0, 1, 40, '=');
        std::print("           POTWIERDZENIE ZAKUPU");
        print_divider(1, 1, 40, '=');
        std::print(" Koszt {} esencji to: {} MORA\n"
            " Czy na pewno chcesz dokonać zakupu?\n\n"
            "   [ Y ] Tak      [ N ] Nie", essence_count, final_cost);
        print_divider(2, 1, 40);
        std::print(" > ");

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            return;
        }

        hide_console_cursor();
        clear_all();

        if (choice == 'Y' || choice == 'y') {
            if (player.spend_mora(final_cost)) {
                const std::uint32_t final_power{ static_cast<std::uint32_t>(essence_count) * 5 };
                player.add_hit_power(final_power);

                print_divider(0, 1, 40, '=');
                std::print("                 BAZAR\n"
                    "               Mag Lahib");
                print_divider(1, 2, 40, '=');
                std::print("  - {} MORA\n\n"
                    "  + {} pkt. obrażeń", final_cost, final_power);
                print_divider(2, 2, 40);
                print_continue_prompt();

                get();
                console_clear();
                return;
            } else {
                std::print("  Lahib: Mnie nie oszukasz. Jeśli nie masz kasy to nie zawracaj mi czapy.\n");
                wait_s(4);
            }
        }
    }
}

void bazar_tracker(Player& player) {
    while(true) {
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "          Tropicielka Zireael");
        print_divider(1, 2, 40, '=');
        std::print("  1. Kolczuga\n"
            "  2. Kusza\n"
            "  0. Powrót");
        print_divider(2, 1, 40);
        std::print(" > ");

        if (bazar_tracker_choice(player)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_tracker_choice(Player& player) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    clear_all();

    switch (choice) {
    case 1:
        bazar_tracker_kolczuga(player);
        return false;
    case 2:
        bazar_tracker_kusza(player);
        return false;
    case 0:
        return true;
    default:
        return false;
    }

    return false;
}

void bazar_tracker_kolczuga(Player& player) {
    while (true) {
        std::size_t kolczuga_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == KOLCZUGA_ID) {
                ++kolczuga_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "          Tropicielka Zireael");
        print_divider(1, 2, 40, '=');
        std::print("   Kolczuga x1 = {} MORA\n"
            "   Posiadasz Kolczuga: x{}", BazarPrice::KOLCZUGA, kolczuga_count);
        print_divider(2, 1, 40);
        std::print(" Zireael: Za solidną kolczugę jestem w stanie dać ci {}. Ile jesteś ich w stanie sprzedać? : ", BazarPrice::KOLCZUGA);

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice > 0 && kolczuga_count >= static_cast<std::size_t>(choice)) {
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(KOLCZUGA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * BazarPrice::KOLCZUGA };
            player.add_mora(profit);

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "          Tropicielka Zireael");
            print_divider(1, 2, 40, '=');
            std::print(" - Kolczuga x{}\n\n"
                " + {} MORA", count, profit);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            console_clear();
            return;
        } else if (choice == 0) {
            return;
        } else {
            if (player.get_gender() == Gender::FEMALE) {
                std::print(" Zireael: Chyba na głowę upadłaś! Mnie oszukać? Chyba w snach!\n");
            } else {
                std::print(" Zireael: Chyba na głowę upadłeś! Mnie oszukać? Chyba w snach!\n");
            }
            wait_s(3);
        }
    }
}

void bazar_tracker_kusza(Player& player) {
    while (true) {
        std::size_t kusza_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == KUSZA_ID) {
                ++kusza_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "          Tropicielka Zireael");
        print_divider(1, 2, 40, '=');
        std::print("   Kusza x1 = {} MORA\n"
            "   Posiadasz Kusza: x{}", BazarPrice::KUSZA, kusza_count);
        print_divider(2, 1, 40);
        std::print(" Zireael: Za kuszę dam ci {}. Ile jesteś ich w stanie sprzedać? : ", BazarPrice::KUSZA);

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice > 0 && kusza_count >= static_cast<std::size_t>(choice)) {
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(KUSZA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * BazarPrice::KUSZA };
            player.add_mora(profit);

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "          Tropicielka Zireael");
            print_divider(1, 2, 40, '=');
            std::print("  - Kusza x{}\n\n"
                "  + {} MORA", count, profit);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            console_clear();
            return;
        } else if (choice == 0) {
            return;
        } else {
            if (player.get_gender() == Gender::FEMALE) {
                std::print(" Zireael: Chyba na głowę upadłaś! Mnie oszukać? Chyba w snach!\n");
            } else {
                std::print(" Zireael: Chyba na głowę upadłeś! Mnie oszukać? Chyba w snach!\n");
            }
            wait_s(3);
        }
    }
}

void bazar_hustler(Player& player) {
    while(true) {
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "            Kanciarz Mietek");
        print_divider(1, 2, 40, '=');
        std::print("   Los x1 = {} MORA\n"
            "   Posiadasz los: x{}\n\n"
            "   1. Kup los na loterię\n"
            "   2. Wykorzystaj los\n"
            "   0. Powrót", BazarPrice::LOTTERY_TICKET, player.get_lottery_tickets());
        print_divider(2, 1, 40);
        std::print(" Mietek: Bonjour! Co {} sobie życzy? : ",
            (player.get_gender() == Gender::FEMALE) ? "Pani" : "Pan");

        if (bazar_hustler_choice(player)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_hustler_choice(Player& player) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    clear_all();

    switch (choice) {
    case 1:
        bazar_hustler_buy(player);
        return false;
    case 2:
        if (player.get_lottery_tickets() < 1) {
            std::print(" Mietek: Chcesz grać nie mając losów? U mnie na pewno ci się nie uda.\n");
            wait_s(4);
            return false;
        } else {
            lottery_system(player);
            return false;
        }
    case 0:
        return true;
    default:
        return false;
    }

    return false;
}

void bazar_hustler_buy(Player& player) {
    console_clear();
    std::int32_t ticket_count{};
    
    print_divider(0, 1, 40, '=');
    std::print("                 BAZAR\n"
        "            Kanciarz Mietek");
    print_divider(1, 2, 40, '=');
    std::print("   Los x1 = {} MORA\n"
        "   Posiadasz: {} MORA", BazarPrice::LOTTERY_TICKET, player.get_mora());
    print_divider(2, 1, 40);
    std::print(" Mietek: {}! Ile losów Ci potrzeba? : ",
        (player.get_gender() == Gender::FEMALE) ? "Szefowo" : "Szefie");

    show_console_cursor();
    if (!(std::cin >> ticket_count)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return;
    }
    
    hide_console_cursor();
    input_clear();

    if (ticket_count < 0) {
        console_clear();
        std::print(" Mietek: Mnie nie oszukasz!\n");
        wait_s(3);
        return;
    } else if (ticket_count == 0) {
        return;
    }

    const auto cost{ static_cast<std::uint64_t>(ticket_count) * BazarPrice::LOTTERY_TICKET };

    if (cost > player.get_mora()) {
        console_clear();
        std::print(" Mietek: Słuchaj no jeno byczku. Jeszcze raz odwalisz taką krzywą akcję a nie będzie już tak miło.\n");
        wait_s(4);
        return;
    }

    const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

    console_clear();

    char choice{};

    print_divider(0, 1, 40, '=');
    std::print("           POTWIERDZENIE ZAKUPU");
    print_divider(1, 1, 40, '=');
    std::print(" Koszt {} losów to: {} MORA\n"
        " Czy na pewno chcesz dokonać zakupu?\n\n"
        "   [ Y ] Tak      [ N ] Nie", ticket_count, final_cost);
    print_divider(2, 1, 40);
    std::print(" > ");

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return;
    }

    hide_console_cursor();
    clear_all();

    if (choice == 'Y' || choice == 'y') {
        if (player.spend_mora(final_cost)) { 
            player.add_lottery_tickets(static_cast<std::uint32_t>(ticket_count));

            print_divider(0, 1, 40, '=');
            std::print("                 BAZAR\n"
                "            Kanciarz Mietek");
            print_divider(1, 2, 40, '=');
            std::print("  - {} MORA\n\n"
                "  + Los na Loterię x{}", final_cost, ticket_count);
            print_divider(2, 2, 40);
            print_continue_prompt();

            get();
            return;
        } else {
            std::print(" Mietek: Słuchaj no jeno byczku. Jeszcze raz odwalisz taką krzywą akcję a nie będzie już tak miło.\n");
            wait_s(4);
            return;
        }
    }

    return;
}

void bazar_alchemist_potion(Player& player) {
    while (true) {
        char choice{};
        std::int32_t potion_count{};

        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                 BAZAR\n"
            "             Alchemik Ronin");
        print_divider(1, 2, 40, '=');
        std::print("   Mikstura Zdrowia x1 = {} MORA\n"
            "   Posiadasz: Mikstura Zdrowia x{}\n"
            "   Posiadasz: {} MORA",
            BazarPrice::HEAL_POTION, player.get_health_potions(), player.get_mora());
        print_divider(2, 1, 40);
        std::print(" Ronin: Ile fiolek tego specyfiku potrzebujesz? : ");

        show_console_cursor();
        if (!(std::cin >> potion_count)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (potion_count < 0) {
            console_clear();
            std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klątwę!\n");
            wait_s(3);
            continue;
        } else if (potion_count == 0) {
            return;
        }

        const auto cost{ static_cast<std::uint64_t>(potion_count) * BazarPrice::HEAL_POTION };

        if (cost > player.get_mora()) {
            console_clear();
            std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klątwę!\n");
            wait_s(3);
            continue;
        }

        const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("           POTWIERDZENIE ZAKUPU");
        print_divider(1, 1, 40, '=');
        std::print(" Koszt {} mikstur to: {} MORA\n"
            " Czy na pewno chcesz dokonać zakupu?\n\n"
            "   [ Y ] Tak      [ N ] Nie", potion_count, final_cost);
        print_divider(2, 1, 40);
        std::print(" > ");

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        clear_all();

        if (choice == 'Y' || choice == 'y') {
            if (player.spend_mora(final_cost)) {
                player.add_health_potions(static_cast<std::uint32_t>(potion_count));

                print_divider(0, 1, 40, '=');
                std::print("                 BAZAR\n"
                    "             Alchemik Ronin");
                print_divider(1, 2, 40, '=');
                std::print("  - {} MORA\n\n"
                    "  + Mikstura Zdrowia x{}", final_cost, potion_count);
                print_divider(2, 2, 40);
                print_continue_prompt();

                get();
                console_clear();
                return;
            } else {
                std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klątwę!");
                wait_s(3);
                continue;
            }
        }
    }
}