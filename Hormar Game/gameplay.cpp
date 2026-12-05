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

void loot_system(Player& player) {
    bool all_slots_full{ true };
    std::vector<size_t> empty_slots{};
    const std::array<std::string, 5> LOOT_ITEMS{ "Sztylet", "Kusza", "Jad Potwora", "Kolczuga", "Ostrze" };

    for (size_t i{ 0 }; i < player.equipment.size(); ++i) {
        if (player.equipment[i] == 0) {
            all_slots_full = false;
            empty_slots.push_back(i);
        }
    }

    if (!all_slots_full && !empty_slots.empty()) {
        size_t random_empty_id{ empty_slots[static_cast<size_t>(irandom(0, static_cast<int>(empty_slots.size() - 1)))] };
        size_t loot_id{ static_cast<size_t>(irandom(1, 5)) };
        player.equipment[random_empty_id] = loot_id;

        std::println(" + {} x1", LOOT_ITEMS[loot_id - 1]);
    }
}

void lvl_system(Player& player, Game& game, Enemy& enemy) {
    if (player.exp >= 3500) {
        player.lvl += 1;
        player.hit_power += 5;
        enemy.hit_power_base += 10;
        player.mora += 1500;
        player.exp -= 3500;

        if (player.lvl == 5) { 
            game.chapter = 2;
        } else if (player.lvl == 10) { 
            game.chapter = 3;
        } else if (player.lvl >= 15) {
            game.chapter = 4;
        }
    }
}

void mora_random_add_system(unsigned int x, unsigned int y, Player& player) {
    unsigned int add_mora{ static_cast<unsigned int>(irandom(x, y)) };

    std::print(" + {} MORA\n", add_mora);

    player.mora += add_mora;
}

void exp_random_add_system(unsigned int x, unsigned int y, Player& player) {
    unsigned int add_exp{ static_cast<unsigned int>(irandom(x, y)) };

    std::print(" + {} EXP\n", add_exp);

    player.exp += add_exp;
}

void combat_system(Player& player, Game& game, Enemy& enemy) {
    int enemy_hp{ 100 };
    constexpr int player_min_hp{ 0 };
    constexpr std::array<char, 2> COMBAT_BUTTON{ 'X', 'x' };
    constexpr std::array<char, 2> ESCAPE_BUTTON{ 'E', 'e' };
    size_t enemy_id{ static_cast<size_t>(irandom(0, static_cast<int>((enemy.ENEMIES_LIST.size() - 1)))) };
    unsigned int enemy_hit_power{ enemy.hit_power_base + static_cast<unsigned int>(irandom(1, 10)) };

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
            enemy.ENEMIES_LIST[enemy_id],
            player.hit_power,
            enemy_hit_power,
            COMBAT_BUTTON[0],
            ESCAPE_BUTTON[0]
        );

        show_console_cursor();
        if (std::cin >> player_choice) {
            if (player_choice == COMBAT_BUTTON[0] || player_choice == COMBAT_BUTTON[1]) {
                ++player.matches;
                console_clear();
                break;
            } else if (player_choice == ESCAPE_BUTTON[0] || player_choice == ESCAPE_BUTTON[1]) {
                ++player.escape;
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
            tura);

        wait_s(1);

        if (player.hp > player_min_hp && enemy_hp > 0) {
            std::print(" Gracz atakuje i zadaje przeciwnikowi {} pkt obrażeń!\n", player.hit_power);
            enemy_hp -= player.hit_power;
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::print(" Przeciwnikowi zostało {} hp!\n", enemy_hp);
        } else {
            std::print(" Przeciwnikowi zostało 0 hp!\n");
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::print("\n Przeciwnik atakuje i zadaje graczowi {} pkt obrażeń!\n", enemy_hit_power);
            player.hp -= enemy_hit_power;
            if (player.hp < player_min_hp) {
                player.hp = player_min_hp; 
            }
        }

        wait_s(1);

        if (player.hp > player_min_hp) {
            std::print(" Graczowi zostało {} hp!\n", player.hp);
        } else {
            std::print(" Graczowi zostało 0 hp!\n");
        }

        std::print("\n----------------------------------------");

        wait_s(2);
        console_clear();
        ++tura;

    } while (player.hp > player_min_hp && enemy_hp > 0);

    if (player.hp > enemy_hp) { // PLAYER WIN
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
        ++player.wins;
    } else if (player.hp < enemy_hp) { // ENEMY WIN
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
    } else { // TIE
        std::print("========================================\n"
            "                 REMIS                  \n"
            "========================================\n\n"
            " Walka zakończyła się remisem!\n\n"
        );
        mora_random_add_system(500, 1000, player);
        std::print("\n");
        exp_random_add_system(250, 500, player);
        std::print("\n----------------------------------------\n\n");
        ++player.draws;
    }

    lvl_system(player, game, enemy);

    input_clear();
    std::print(" Kliknij przycisk [ ENTER ] aby kontynuować");
    get();

    return;
}

void healing_system(Player& player) {
    if (player.hp != 100) {
        if (player.health_potions > 0) {
            player.health_potions -= 1;
            player.hp = player.max_hp;
            ++player.heal;
        } else {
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
        unsigned int choice{};
        unsigned int win_number{ static_cast<unsigned int>(irandom(1, 10)) };
        constexpr unsigned int WIN_REWARD{ 1500 };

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

        --player.lottery_tickets;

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
            player.mora += WIN_REWARD;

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