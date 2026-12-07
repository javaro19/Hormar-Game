// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "bazar.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "objects.hpp"

#include <iostream>
#include <cstddef>
#include <print>
#include <cstdio>
#include <algorithm>
#include <cstdint>

void bazar_smith(Player& player, BazarPrice bprice) {
    while(true) {
		console_clear();

        std::print(
            "========================================\n"
            "                 BAZAR                  \n"
            "              Kowal Borko               \n"
            "========================================\n\n"
            "  1. Ostrze\n"
            "  2. Sztylet\n"
            "  0. Powrót\n\n"
            "----------------------------------------\n"
            " > "
        );

        if (bazar_smith_choice(player, bprice)) {
            return;
        }
	}
}

[[nodiscard]] bool bazar_smith_choice(Player& player, BazarPrice bprice) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        bazar_smith_ostrze(player, bprice);
        return false;
    case 2:
        console_clear();
        bazar_smith_sztylet(player, bprice);
        return false;
    case 0:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}

void bazar_smith_ostrze(Player& player, BazarPrice bprice) {
    while (true) {
        std::size_t ostrze_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == OSTRZE_ID) {
                ++ostrze_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "       Kowal Borko       \n"
            "===========================\n\n"
            "   Ostrze x1 = {} MORA\n"
            "   Posiadasz Ostrze: x{}\n\n"
            "---------------------------\n\n"
            " Borko: Dam ci {} za sztuke. Ile ich dla mnie masz? : ",
            bprice.OSTRZE,
            ostrze_count,
            bprice.OSTRZE
        );

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice > 0 && ostrze_count >= static_cast<std::size_t>(choice)) {
            console_clear();
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(OSTRZE_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * bprice.OSTRZE };
            player.add_mora(profit);

            std::print(
                "===========================\n"
                "          BAZAR       \n"
                "       Kowal Borko       \n"
                "===========================\n\n"
                " - Ostrze x{}\n\n"
                " + {} MORA\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                count,
                profit
            );
            get();
            console_clear();
            return;
        } else if (choice == 0) {
            console_clear();
            return;
        } else {
            console_clear();
            std::print(" Borko: Chcesz sprzedać coś, czego nie masz? Nie ze mną te numery!\n");
            wait_s(3);
        }
    }
}

void bazar_smith_sztylet(Player& player, BazarPrice bprice) {
    while (true) {
        std::size_t sztylet_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == SZTYLET_ID) {
                ++sztylet_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        std::print(
            "===========================\n"
            "          BAZAR       \n"
            "       Kowal Borko       \n"
            "===========================\n\n"
            "   Sztylet x1 = {} MORA\n"
            "   Posiadasz Sztylet: x{}\n"
            "---------------------------\n\n"
            " Borko: Dam ci {} za sztukę. Ile ich dla mnie masz? : ",
            bprice.SZTYLET,
            sztylet_count,
            bprice.SZTYLET
        );

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice > 0 && sztylet_count >= static_cast<std::size_t>(choice)) {
            console_clear();
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(SZTYLET_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * bprice.SZTYLET };
            player.add_mora(profit);

            std::print(
                "===========================\n"
                "          BAZAR       \n"
                "       Kowal Borko       \n"
                "===========================\n\n"
                " - Sztylet x{}\n\n"
                " + {} MORA\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                count,
                profit
            );
            get();
            console_clear();
            return;
        } else if (choice == 0) {
            console_clear();
            return;
        } else {
            console_clear();
            std::print(" Borko: Chcesz sprzedać coś, czego nie masz? Nie ze mną te numery!\n");
            wait_s(3);
        }
    }
}

void bazar_wizard(Player& player, BazarPrice bprice) {
    while(true) {
        console_clear();

        std::print(
            "========================================\n"
            "                 BAZAR                  \n"
            "               Mag Lahib                \n"
            "========================================\n\n"
            "  1. Jad potwora\n"
            "  2. Amulet wilka\n"
            "  0. Powrót\n\n"
            "----------------------------------------\n"
            " > "
        );

        if (bazar_wizard_choice(player, bprice)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_wizard_choice(Player& player, BazarPrice bprice) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        bazar_wizard_venom(player, bprice);
        return false;
    case 2:
        console_clear();
        bazar_wizard_amulet(player, bprice);
        return false;
    case 0:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}

void bazar_wizard_venom(Player& player, BazarPrice bprice) {
    while (true) {
        std::size_t jad_potwora_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == JAD_POTWORA_ID) {
                ++jad_potwora_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "        Mag Lahib       \n"
            "================================\n\n"
            "   Jad Potwora x1 = {} MORA\n"
            "   Posiadasz Jad Potwora: x{}\n\n"
            "--------------------------------\n\n"
            " Lahib: Dam ci {} za fiolkę. Ile udało ci sie ich zebrać? : ",
            bprice.JAD_POTWORA,
            jad_potwora_count,
            bprice.JAD_POTWORA
        );
        
        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!\n");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice > 0 && jad_potwora_count >= static_cast<std::size_t>(choice)) {
            console_clear();
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(JAD_POTWORA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * bprice.JAD_POTWORA };
            player.add_mora(profit);

            std::print(
                "================================\n"
                "          BAZAR       \n"
                "        Mag Lahib       \n"
                "================================\n\n"
                " - Jad Potwora x{}\n\n"
                " + {} MORA\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                count,
                profit
            );
            get();
            console_clear();
            return;
        }
        else if (choice == 0) {
            console_clear();
            return;
        }
        else {
            console_clear();
            std::print(" Lahib: Mnie nie oszukasz. Jeśli nie masz towaru to idź go poszukaj.\n");
            wait_s(3);
        }
    }
}

void bazar_wizard_amulet(Player& player, BazarPrice bprice) {
    while (true) {
        std::int32_t amulet_count{};

        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "        Mag Lahib       \n"
            "================================\n\n"
            "   Amulet Wilka x1 = {} MORA\n"
            "   Posiadasz: {} MORA\n\n"
            "--------------------------------\n\n"
            " Lahib: W tych amuletach drzemie ogromna moc. Ile ich potrzebujesz? : ",
            bprice.POWER_AMULET,
            player.get_mora()
        );

        show_console_cursor();
        if (!(std::cin >> amulet_count)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (amulet_count < 0) {
            console_clear();
            std::print(" Lahib: Mnie nie oszukasz.\n");
            wait_s(3);
            continue;
        } else if (amulet_count == 0) {
            return;
        }

        const auto cost{ static_cast<std::uint64_t>(amulet_count) * bprice.POWER_AMULET };

        if (cost > player.get_mora()) {
            console_clear();
            std::print("  Lahib: Mnie nie oszukasz. Jeśli nie masz kasy to nie zawracaj mi czapy.\n");
            wait_s(4);
            continue;
        }

        const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

        console_clear();

        char choice{};

        std::print("========================================\n"
            "           POTWIERDZENIE ZAKUPU         \n"
            "========================================\n"
            " Koszt {} amuletów to: {} MORA\n"
            " Czy na pewno chcesz dokonać zakupu?\n\n"
            "   [ Y ] Tak      [ N ] Nie\n\n"
            "----------------------------------------\n"
            " > ",
            amulet_count,
            final_cost
        );
        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            return;
        }

        hide_console_cursor();
        input_clear();

        if (choice == 'Y' || choice == 'y') {
            if (player.spend_mora(final_cost)) {
                console_clear();
                const std::uint32_t final_power{ static_cast<std::uint32_t>(amulet_count) * 5 };
                player.add_hit_power(final_power);
                std::print(
                    "================================\n"
                    "          BAZAR       \n"
                    "        Mag Lahib       \n"
                    "================================\n\n"
                    " - {} MORA\n\n"
                    " + {} pkt. obrażeń\n\n"
                    "--------------------------------\n\n"
                    " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                    final_cost,
                    final_power
                );
                get();
                console_clear();
                return;
            } else {
                console_clear();
                std::print("  Lahib: Mnie nie oszukasz. Jeśli nie masz kasy to nie zawracaj mi czapy.\n");
                wait_s(4);
            }
        }
    }
}

void bazar_tracker(Player& player, BazarPrice bprice) {
    while(true) {
        console_clear();

        std::print(
            "========================================\n"
            "                 BAZAR                  \n"
            "          Tropicielka Zireael           \n"
            "========================================\n\n"
            "  1. Kolczuga\n"
            "  2. Kusza\n"
            "  0. Powrót\n\n"
            "----------------------------------------\n"
            " > "
        );

        if (bazar_tracker_choice(player, bprice)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_tracker_choice(Player& player, BazarPrice bprice) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        bazar_tracker_kolczuga(player, bprice);
        return false;
    case 2:
        console_clear();
        bazar_tracker_kusza(player, bprice);
        return false;
    case 0:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}

void bazar_tracker_kolczuga(Player& player, BazarPrice bprice) {
    while (true) {
        std::size_t kolczuga_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == KOLCZUGA_ID) {
                ++kolczuga_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "   Tropicielka Zireael       \n"
            "================================\n\n"
            "   Kolczuga x1 = {} MORA\n"
            "   Posiadasz Kolczuga: x{}\n\n"
            "--------------------------------\n\n"
            " Zireael: Za solidną kolczugę jestem w stanie dać ci {}. Ile jesteś ich w stanie sprzedać? : ",
            bprice.KOLCZUGA,
            kolczuga_count,
            bprice.KOLCZUGA
        );

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice > 0 && kolczuga_count >= static_cast<std::size_t>(choice)) {
            console_clear();
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(KOLCZUGA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * bprice.KOLCZUGA };
            player.add_mora(profit);

            std::print(
                "================================\n"
                "          BAZAR       \n"
                "   Tropicielka Zireael       \n"
                "================================\n\n"
                " - Kolczuga x{}\n\n"
                " + {} MORA\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                count,
                profit
            );
            get();
            console_clear();
            return;
        } else if (choice == 0) {
            console_clear();
            return;
        } else {
            console_clear();
            if (player.get_gender() == Gender::FEMALE) {
                std::print(" Zireael: Chyba na głowę upadłaś! Mnie oszukać? Chyba w snach!\n");
            } else {
                std::print(" Zireael: Chyba na głowę upadłeś! Mnie oszukać? Chyba w snach!\n");
            }
            wait_s(3);
        }
    }
}

void bazar_tracker_kusza(Player& player, BazarPrice bprice) {
    while (true) {
        std::size_t kusza_count{ 0 };

        std::ranges::for_each(player.get_equipment(), [&](auto& slot) {
            if (slot == KUSZA_ID) {
                ++kusza_count;
            }
        });

        std::int32_t choice{};
        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "   Tropicielka Zireael       \n"
            "================================\n\n"
            "   Kusza x1 = {} MORA\n"
            "   Posiadasz Kusza: x{}\n\n"
            "--------------------------------\n\n"
            " Zireael: Za kuszę dam ci {}. Ile jesteś ich w stanie sprzedać? : ",
            bprice.KUSZA,
            kusza_count,
            bprice.KUSZA
        );

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice > 0 && kusza_count >= static_cast<std::size_t>(choice)) {
            console_clear();
            const auto count{ static_cast<std::size_t>(choice) };
            if (player.remove_item(KUSZA_ID, count) != count) {
                std::println(stderr, "BŁĄD: Nie udało się poprawnie usunąć łupów z ekwipunku!");
            }

            std::uint32_t profit{ static_cast<std::uint32_t>(count) * bprice.KUSZA };
            player.add_mora(profit);

            std::print(
                "================================\n"
                "          BAZAR       \n"
                "   Tropicielka Zireael       \n"
                "================================\n\n"
                " - Kusza x{}\n\n"
                " + {} MORA\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                count,
                profit
            );
            get();
            console_clear();
            return;
        } else if (choice == 0) {
            console_clear();
            return;
        } else {
            console_clear();
            if (player.get_gender() == Gender::FEMALE) {
                std::print(" Zireael: Chyba na głowę upadłaś! Mnie oszukać? Chyba w snach!\n");
            } else {
                std::print(" Zireael: Chyba na głowę upadłeś! Mnie oszukać? Chyba w snach!\n");
            }
            wait_s(3);
        }
    }
}

void bazar_hustler(Player& player, BazarPrice bprice) {
    while(true) {
        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "     Kanciarz Mietek       \n"
            "================================\n\n"
            "   Los x1 = {} MORA\n"
            "   Posiadasz los: x{}\n\n"
            "   1. Kup los na loterię\n"
            "   2. Wykorzystaj los\n"
            "   0. Powrót\n\n"
            "--------------------------------\n\n"
            " Mietek: Bonjour! Co {} sobie życzy? : ",
            bprice.LOTTERY_TICKET,
            player.get_lottery_tickets(),
            (player.get_gender() == Gender::FEMALE) ? "Pani" : "Pan"
        );

        if (bazar_hustler_choice(player, bprice)) {
            return;
        }
    }
}

[[nodiscard]] bool bazar_hustler_choice(Player& player, BazarPrice bprice) {
    std::int32_t choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        bazar_hustler_buy(player, bprice);
        return false;
    case 2:
        console_clear();
        if (player.get_lottery_tickets() < 1) {
            std::print(" Mietek: Chcesz grać nie mając losów? U mnie na pewno ci się nie uda.\n");
            wait_s(4);
            return false;
        } else {
            lottery_system(player);
            return false;
        }
    case 0:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}

void bazar_hustler_buy(Player& player, BazarPrice bprice) {
    console_clear();
    std::int32_t ticket_count{};

    std::print(
        "================================\n"
        "          BAZAR       \n"
        "     Kanciarz Mietek       \n"
        "================================\n\n"
        "   Los x1 = {} MORA\n"
        "   Posiadasz: {} MORA\n\n"
        "--------------------------------\n\n"
        " Mietek: {}! Ile losów Ci potrzeba? : ",
        bprice.LOTTERY_TICKET,
        player.get_mora(),
        (player.get_gender() == Gender::FEMALE) ? "Szefowo" : "Szefie"
    );
    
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

    const auto cost{ static_cast<std::uint64_t>(ticket_count) * bprice.LOTTERY_TICKET };

    if (cost > player.get_mora()) {
        console_clear();
        std::print(" Mietek: Słuchaj no jeno byczku. Jeszcze raz odwalisz taką krzywą akcję a nie będzie już tak miło.\n");
        wait_s(4);
        return;
    }

    const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

    console_clear();

    char choice{};

    std::print("========================================\n"
        "           POTWIERDZENIE ZAKUPU         \n"
        "========================================\n"
        " Koszt {} losów to: {} MORA\n"
        " Czy na pewno chcesz dokonać zakupu?\n\n"
        "   [ Y ] Tak      [ N ] Nie\n\n"
        "----------------------------------------\n"
        " > ",
        ticket_count,
        final_cost
    );
    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return;
    }

    hide_console_cursor();
    input_clear();

    if (choice == 'Y' || choice == 'y') {
        if (player.spend_mora(final_cost)) {
            console_clear();
            player.add_lottery_tickets(static_cast<std::uint32_t>(ticket_count));
            std::print(
                "================================\n"
                "          BAZAR       \n"
                "     Kanciarz Mietek       \n"
                "================================\n\n"
                " - {} MORA\n\n"
                " + Los na Loterię x{}\n\n"
                "--------------------------------\n\n"
                " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                final_cost,
                ticket_count
            );
            get();
            console_clear();
            return;
        } else {
            console_clear();
            std::print(" Mietek: Słuchaj no jeno byczku. Jeszcze raz odwalisz taką krzywą akcję a nie będzie już tak miło.\n");
            wait_s(4);
            return;
        }
    }

    return;
}

void bazar_alchemist_potion(Player& player, BazarPrice bprice) {
    while (true) {
        char choice{};
        std::int32_t potion_count{};

        console_clear();

        std::print(
            "================================\n"
            "          BAZAR       \n"
            "     Alchemik Ronin       \n"
            "================================\n\n"
            "   Mikstura Zdrowia x1 = {} MORA\n"
            "   Posiadasz: Mikstura Zdrowia x{}\n"
            "   Posiadasz: {} MORA\n\n"
            "--------------------------------\n\n"
            " Ronin: Ile fiolek tego specyfiku potrzebujesz? : ",
            bprice.HEAL_POTION,
            player.get_health_potions(),
            player.get_mora()
        );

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
            std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klatwę!\n");
            wait_s(3);
            continue;
        } else if (potion_count == 0) {
            return;
        }

        const auto cost{ static_cast<std::uint64_t>(potion_count) * bprice.HEAL_POTION };

        if (cost > player.get_mora()) {
            console_clear();
            std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klątwę!\n");
            wait_s(3);
            continue;
        }

        const std::uint32_t final_cost{ static_cast<std::uint32_t>(cost) };

        console_clear();

        std::print("========================================\n"
            "           POTWIERDZENIE ZAKUPU         \n"
            "========================================\n"
            " Koszt {} mikstur to: {} MORA\n"
            " Czy na pewno chcesz dokonać zakupu?\n\n"
            "   [ Y ] Tak      [ N ] Nie\n\n"
            "----------------------------------------\n"
            " > ",
            potion_count,
            final_cost
        );
        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice == 'Y' || choice == 'y') {
            if (player.spend_mora(final_cost)) {
                console_clear();
                player.add_health_potions(static_cast<std::uint32_t>(potion_count));

                std::print(
                    "================================\n"
                    "          BAZAR       \n"
                    "     Alchemik Ronin       \n"
                    "================================\n\n"
                    " - {} MORA\n\n"
                    " + Mikstura Zdrowia x{}\n\n"
                    "--------------------------------\n\n"
                    " Kliknij przycisk [ ENTER ] aby kontynuować\n",
                    final_cost,
                    potion_count
                );
                get();
                console_clear();
                return;
            } else {
                console_clear();
                std::print(" Ronin: Za taką próbę oszustwa rzucę na ciebie klątwę!");
                wait_s(3);
                continue;
            }
        }
    }
}