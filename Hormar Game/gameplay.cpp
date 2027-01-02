// Copyright (C) 2026-2027 Amelia Misiek (Mela)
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
#include <algorithm>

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
            std::println("  + {} x1", LOOT_ITEMS[loot_id - 1]);
        } else {
            std::println(stderr, "BŁĄD: Nie udało się przyznać zdobytego przedmiotu!");
        }
    }
}

void lvl_system(Player& player, Game& game, Enemy& enemy) {
    if (player.spend_exp(3500)) {
        player.add_lvl(1);
        player.add_hit_power(5);
        enemy.add_hit_power_base(10);
        enemy.add_heroes_hit_power_base(10);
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
    const std::uint32_t honor{ player.get_honor() };

    if (honor < 125) {
        add_mora += 0;
    } else if (honor >= 125 && honor < 150) {
        add_mora += static_cast<std::uint32_t>(irandom(100, 250));
    } else if (honor >= 150 && honor < 175) {
        add_mora += static_cast<std::uint32_t>(irandom(250, 500));
    } else {
        add_mora += static_cast<std::uint32_t>(irandom(500, 1000));
    }

    player.add_mora(add_mora);

    std::print("  + {} MORA\n", add_mora);
}

void exp_random_add_system(std::uint32_t x, std::uint32_t y, Player& player) {
    std::uint32_t add_exp{ static_cast<std::uint32_t>(irandom(static_cast<std::int32_t>(x), static_cast<std::int32_t>(y))) };
    const std::uint32_t honor{ player.get_honor() };

    if (honor < 125) {
        add_exp += 0;
    } else if (honor >= 125 && honor < 150) {
        add_exp += static_cast<std::uint32_t>(irandom(500, 750));
    } else if (honor >= 150 && honor < 175) {
        add_exp += static_cast<std::uint32_t>(irandom(750, 1250));
    } else {
        add_exp += static_cast<std::uint32_t>(irandom(1250, 1650));
    }

    player.add_exp(add_exp);

    std::print("  + {} EXP\n", add_exp);
}

void honor_spend_system(Player& player, std::uint32_t enemy_hit_power) {
    if (player.get_hp() <= 50 || player.get_hit_power() <= enemy_hit_power) { 
        return;
    }

    const std::uint32_t raw_diff{ player.get_hit_power() - enemy_hit_power };
    const std::uint32_t penalty{ std::min<std::uint32_t>(raw_diff, 25) };
    player.spend_honor(penalty);
}

void honor_add_system(Player& player, bool is_hero) {
    std::uint32_t points{ static_cast<std::uint32_t>(irandom(5, 10)) };
    const std::uint32_t lvl{ player.get_lvl() };

    if (lvl <= 5) {
        points += 0;
    } else if (lvl <= 10) {
        points += static_cast<std::uint32_t>(irandom(1, 4));
    } else if (lvl <= 15) {
        points += static_cast<std::uint32_t>(irandom(4, 8));
    } else {
        points += static_cast<std::uint32_t>(irandom(8, 12));
    }

    if (is_hero) { points += static_cast<std::uint32_t>(irandom(10, 20)); }

    player.add_honor(points);
}

void combat_system(Player& player, Game& game, Enemy& enemy) {
    constexpr std::array<char, 2> COMBAT_BUTTON{ 'X', 'x' };
    constexpr std::array<char, 2> ESCAPE_BUTTON{ 'E', 'e' };
    std::size_t enemy_idx{};
    std::uint32_t enemy_hit_power{};
    bool is_hero{ enemy.is_hero() };
    if (!is_hero) {
        enemy_idx = static_cast<std::size_t>(irandom(0, static_cast<std::int32_t>(enemy.get_enemies_list().size() - 1)));
        enemy_hit_power = enemy.get_hit_power_base() + static_cast<std::uint32_t>(irandom(1, 10));
        if (player.has_low_honor()) { enemy_hit_power += static_cast<std::uint32_t>(irandom(1, 3)); }
    } else {
        enemy_idx = static_cast<std::size_t>(irandom(0, static_cast<std::int32_t>(enemy.get_heroes_list().size() - 1)));
        enemy_hit_power = enemy.get_heroes_hit_power_base() + static_cast<std::uint32_t>(irandom(1, 10));
        if (player.has_low_honor()) { enemy_hit_power += static_cast<std::uint32_t>(irandom(1, 6)); }
    }

    while (true) {
        char player_choice{};

        print_combat_intro(player, enemy, enemy_idx, enemy_hit_power, is_hero);

        show_console_cursor();
        if (std::cin >> player_choice) {
            if (player_choice == COMBAT_BUTTON[0] || player_choice == COMBAT_BUTTON[1]) {
                player.add_match();
                enemy.reset_hp();
                console_clear();
                break;
            } else if (player_choice == ESCAPE_BUTTON[0] || player_choice == ESCAPE_BUTTON[1]) {
                player.add_escape();
                if(!is_hero) { honor_spend_system(player, enemy_hit_power); }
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

    std::size_t turn{ 1 };

    do {
        print_turn_header(turn);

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

        print_divider(1, 0, 40);

        wait_s(2);
        console_clear();
        ++turn;

    } while (player.is_alive() && enemy.is_alive());

    if (player.is_alive()) {
        print_divider(0, 1, 40, '=');
        std::print("              ZWYCIĘSTWO");
        print_divider(1, 2, 40, '=');
        std::print(" Zwycięsko z walki wyszedł Gracz!\n\n");
        is_hero ? mora_random_add_system(1000, 3500, player) : mora_random_add_system(500, 2000, player);
        std::print("\n");
        is_hero ? exp_random_add_system(2000, 4000, player) : exp_random_add_system(1000, 3000, player);
        std::print("\n");
        loot_system(player);
        honor_add_system(player, is_hero);
        print_divider(1, 2, 40);
        player.add_win();
    } else {
        print_divider(0, 1, 40, '=');
        std::print("                PORAŻKA");
        print_divider(1, 2, 40, '=');
        std::print(" Zwycięsko z walki wyszedł Przeciwnik!");
        print_divider(2, 2, 40);
        print_continue_prompt();

        input_clear();
        get();
        console_clear();
        game_over_screen(player, game);
        return;
    }

    lvl_system(player, game, enemy);

    input_clear();
    print_continue_prompt();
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
        const std::uint32_t win_number{ static_cast<std::uint32_t>(irandom(1, 10))};
        constexpr std::uint32_t WIN_REWARD{ 4200 };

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
        clear_all();

        if (choice < 1 || choice > 10) {
            std::println(stderr, " Mietek: Obstaw liczbę od 1 do 10! Chyba wyraźnie mówię.");
            wait_s(3);
            continue;
        }

        player.spend_lottery_tickets();

        print_divider(0, 1, 40, '=');
        std::print("                LOTERIA");
        print_divider(1, 2, 40, '=');
        std::print( "  - Los na loterię x1");
        print_divider(2, 0, 40);

        wait_s(2);
        console_clear();

        print_divider(0, 1, 40, '=');
        std::print("                LOTERIA");
        print_divider(1, 2, 40, '=');
        std::print(" Obstawiona liczba: {}\n\n", choice);

        wait_s(3);

        std::print(" Wylosowana liczba: {}\n\n\n", win_number);

        wait_s(1);

        if (choice == win_number) {
            std::print(" Mietek: Nie wierzę! Tym razem ci się udało, ale następnym wygram JA!");
            print_divider(2, 0, 40);
            player.add_mora(WIN_REWARD);
            wait_s(4);
            console_clear();
            print_divider(0, 1, 40, '=');
            std::print("                LOTERIA");
            print_divider(1, 2, 40, '=');
            std::print("  + {} MORA", WIN_REWARD);
        } else {
            std::print(" Mietek: HAHA! I co? Szczęście jest dziś po mojej stronie!");
        }
        print_divider(2, 2, 40);
        print_continue_prompt();
        get();
        console_clear();
        return;
    }
}