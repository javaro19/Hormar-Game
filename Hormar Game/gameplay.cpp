// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "gameplay.hpp"
#include "utils.hpp"
#include "screen.hpp"
#include "objects.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <print>
#include <cstdio>
#include <cstdint>

void loot_system(Player& player) {
    bool all_slots_full{ true };
    std::vector<std::size_t> empty_slots{};
    const std::array<std::string, 5> LOOT_ITEMS{ "Sztylet", "Kusza", "Jad Potwora", "Kolczuga", "Ostrze" };

    for (std::size_t i{ 0 }; i < player.get_equipment().size(); ++i) {
        if (player.get_equipment()[i] == 0) {
            all_slots_full = false;
            empty_slots.push_back(i);
        }
    }

    if (!all_slots_full && !empty_slots.empty()) {
        std::size_t random_empty_id{ empty_slots[static_cast<std::size_t>(irandom(0, static_cast<std::int32_t>(empty_slots.size() - 1)))] };
        std::size_t loot_id{ static_cast<size_t>(irandom(1, 5)) };
        if(player.add_item(random_empty_id, static_cast<std::uint32_t>(loot_id))) {
            std::println(" + {} x1", LOOT_ITEMS[loot_id - 1]);
        } else {
            std::println(stderr, "BŁĄD: Nie udało się przyznać zdobytego przedmiotu!");
        }
    }
}

void lvl_system(Player& player, Game& game, Enemy& enemy) {
    if (player.spend_exp(3500)) {
        player.add_lvl(1);
        player.add_hit_power(5);
        enemy.add_hit_power(10);
        player.add_mora(1500);

        if (player.get_lvl() == 5) {
            game.set_chapter(2);
        } else if (player.get_lvl() == 10) {
            game.set_chapter(3);
        } else if (player.get_lvl() >= 15) {
            game.set_chapter(4);
        }
    }
}

void mora_random_add_system(std::uint32_t x, std::uint32_t y, Player& player) {
    std::uint32_t add_mora{ static_cast<std::uint32_t>(irandom(static_cast<std::int32_t>(x), static_cast<std::int32_t>(y))) };

    player.add_mora(add_mora);

    std::print(" + {} MORA\n", add_mora);
}

void exp_random_add_system(std::uint32_t x, std::uint32_t y, Player& player) {
    std::uint32_t add_exp{ static_cast<std::uint32_t>(irandom(static_cast<std::int32_t>(x), static_cast<std::int32_t>(y))) };

    player.add_exp(add_exp);

    std::print(" + {} EXP\n", add_exp);
}

void combat_system(Player& player, Game& game, Enemy& enemy) {
    constexpr std::array<char, 2> COMBAT_BUTTON{ 'X', 'x' };
    constexpr std::array<char, 2> ESCAPE_BUTTON{ 'E', 'e' };
    std::size_t enemy_idx{ static_cast<std::size_t>(irandom(0, static_cast<std::int32_t>((enemy.get_enemies_list().size() - 1))))};
    std::uint32_t enemy_hit_power{ enemy.get_hit_power_base() + static_cast<std::uint32_t>(irandom(1, 10))};

    while (true) {
        char player_choice{};

        std::print("========================================\n"
            "                 WALKA                  \n"
            "========================================\n\n"
            " Przeciwnik: {}\n"
            " Twoje obrażenia: {} pkt.\n"
            " Obrażenia wroga: {} pkt.\n\n"
            "   [ {} ] Rozpocznij walkę\n"
            "   [ {} ] Ucieknij z pola walki\n\n"
            "----------------------------------------\n"
            " > ",
            enemy.get_enemy_idx(enemy_idx),
            player.get_hit_power(),
            enemy_hit_power,
            COMBAT_BUTTON[0],
            ESCAPE_BUTTON[0]
        );

        show_console_cursor();
        if (std::cin >> player_choice) {
            if (player_choice == COMBAT_BUTTON[0] || player_choice == COMBAT_BUTTON[1]) {
                player.add_match();
                enemy.set_max_hp();
                console_clear();
                break;
            } else if (player_choice == ESCAPE_BUTTON[0] || player_choice == ESCAPE_BUTTON[1]) {
                player.add_escape();
                clear_all();
                return;
            }
        } else {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            return;
        }
        hide_console_cursor();
        clear_all();
    }

    hide_console_cursor();

    size_t tura{ 1 };

    do {
        std::print("========================================\n"
            "              TURA {}               \n"
            "========================================\n\n",
            tura
        );

        wait_s(1);

        if (player.is_alive()) {
            std::print(" Gracz atakuje i zadaje przeciwnikowi {} pkt obrażeń!\n", player.get_hit_power());
            wait_s(1);
            if (!enemy.take_damage(player.get_hit_power())) {
                std::print(" Przeciwnikowi zostało 0 hp!\n");
            } else {
                std::print(" Przeciwnikowi zostało {} hp!\n", enemy.get_hp());
            }
        }

        wait_s(1);

        if (enemy.is_alive()) {
            std::print("\n Przeciwnik atakuje i zadaje graczowi {} pkt obrażeń!\n", enemy_hit_power);
            wait_s(1);
            if (!player.take_damage(enemy_hit_power)) {
                std::print(" Graczowi zostało 0 hp!\n");
            } else {
                std::print(" Graczowi zostało {} hp!\n", player.get_hp());
            }
        }

        std::print("\n----------------------------------------");

        wait_s(2);
        console_clear();
        ++tura;

    } while (player.is_alive() && enemy.is_alive());

    if (player.is_alive()) {
        std::print("========================================\n"
            "              ZWYCIĘSTWO               \n"
            "========================================\n\n"
            " Zwycięzko z walki wyszedł Gracz!\n\n"
        );
        mora_random_add_system(500, 2000, player);
        std::print("\n");
        exp_random_add_system(1000, 3000, player);
        std::print("\n");
        loot_system(player);
        std::print("\n----------------------------------------\n\n");
        player.add_win();
    } else if (enemy.is_alive()) {
        std::print("========================================\n"
            "                PORAŻKA                 \n"
            "========================================\n\n"
            " Zwycięzko z walki wyszedł Przeciwnik!\n"
            "\n----------------------------------------\n\n"
            " Kliknij przycisk [ ENTER ] aby kontynuować"
        );
        input_clear();
        get();
        console_clear();
        game_over_screen(player, game);
    } else {
        std::print("========================================\n"
            "                 REMIS                  \n"
            "========================================\n\n"
            " Walka zakończyła się remisem!\n\n"
        );
        mora_random_add_system(500, 1000, player);
        std::print("\n");
        exp_random_add_system(250, 500, player);
        std::print("\n----------------------------------------\n\n");
        player.add_draw();
    }

    lvl_system(player, game, enemy);

    input_clear();
    std::print(" Kliknij przycisk [ ENTER ] aby kontynuować");
    get();

    return;
}

void healing_system(Player& player) {
    if (player.get_hp() != 100) {
        if(!player.use_health_potion()) {
            console_clear();
            std::println(stderr, "BŁĄD: Nie posiadasz mikstur leczenia!");
            wait_s(2);
        }
    } else {
        console_clear();
        std::println(stderr, "BŁĄD: Posiadasz pełen poziom zdrowia!");
        wait_s(2);
    }

    return;
}

void lottery_system(Player& player) {
    while (true) {
        std::uint32_t choice{};
        std::uint32_t win_number{ static_cast<std::uint32_t>(irandom(1, 10))};
        constexpr std::uint32_t WIN_REWARD{ 1500 };

        console_clear();

        std::print(" Mietek: Jaką liczbę od 1 do 10 obstawiasz? : ");
        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        if (choice < 1 || choice > 10) {
            console_clear();
            std::println(stderr, " Mietek: Obstaw liczbę od 1 do 10! Chyba wyraźnie mówię.");
            wait_s(3);
            continue;
        }

        console_clear();

        player.spend_lottery_tickets();

        std::print("========================================\n"
            "                LOTERIA                 \n"
            "========================================\n\n"
            " - Los na loterię x1\n"
            "\n----------------------------------------"
        );

        wait_s(2);

        console_clear();

        std::print("========================================\n"
            "                LOTERIA                 \n"
            "========================================\n\n"
        );

        std::print(" Obstawiona liczba {}\n\n", choice);

        wait_s(3);

        std::print(" Wylosowana liczba: {}\n\n\n", win_number);

        wait_s(1);

        if (choice == win_number) {
            std::print(" Mietek: Nie wierzę! Tym razem ci się udało, ale następnym wygram JA!\n");
            player.add_mora(WIN_REWARD);

            std::print("\n----------------------------------------\n\n");

            std::print(" + {} MORA\n", WIN_REWARD);
        } else {
            std::print(" Mietek: HAHA! I co? Szczęście jest dziś po mojej stronie!\n");
        }
        std::print("\n----------------------------------------\n\n");
        std::print(" Kliknij przycisk [ ENTER ] aby kontynuować\n");
        get();
        console_clear();
        return;
    }
}