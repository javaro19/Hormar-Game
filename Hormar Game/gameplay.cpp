#   include "gameplay.hpp"
#   include "utils.hpp"
#   include "screen.hpp"
#   include "objects.hpp"
#   include "exitcodes.hpp"
#   include "bazar.hpp"

#   include <iostream>
#   include <vector>
#   include <string>
#   include <array>
#   include <print>
#   include <cstdio>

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
        size_t random_empty_id{ empty_slots[static_cast<size_t>(irandom(0, empty_slots.size() - 1))] };
        size_t loot_id{ static_cast<size_t>(irandom(1, 5)) };
        player.equipment[random_empty_id] = loot_id;

        std::println("+ {} x1", LOOT_ITEMS[loot_id - 1]);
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

    std::print("+ {} MORA\n", add_mora);

    player.mora += add_mora;
}

void exp_random_add_system(unsigned int x, unsigned int y, Player& player) {
    unsigned int add_exp{ static_cast<unsigned int>(irandom(x, y)) };

    std::print("+ {} EXP\n", add_exp);

    player.exp += add_exp;
}

void combat_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int enemy_hp{ 100 };
    constexpr int player_min_hp{ 0 };
    constexpr std::array<char, 2> COMBAT_BUTTON{ 'X', 'x' };
    constexpr std::array<char, 2> ESCAPE_BUTTON{ 'E', 'e' };
    size_t enemy_id{ static_cast<size_t>(irandom(0, 9)) };
    unsigned int enemy_hit_power{ enemy.hit_power_base + static_cast<size_t>(irandom(1, 10)) };

    while (true) {
        char player_choice{};

        std::print("Przeciwnik: {}\n"
            "Aktualnie mozesz zadac: {} pkt. obrazen!\n"
            "Przeciwnik moze zadac ci {} pkt. obrazen!\n\n\n"
            "Kliknij [ {} ] aby rozpoczac walke\n"
            "Kliknij [ {} ] aby uciec z pola walki\n",
            enemy.ENEMIES_LIST[enemy_id],
            player.hit_power,
            enemy_hit_power,
            COMBAT_BUTTON[0],
            ESCAPE_BUTTON[0]
        );

        if (std::cin >> player_choice) {
            if (player_choice == COMBAT_BUTTON[0] || player_choice == COMBAT_BUTTON[1]) {
                ++player.matches;
                clean();
                break;
            } else if (player_choice == ESCAPE_BUTTON[0] || player_choice == ESCAPE_BUTTON[1]) {
                ++player.escape;
                input_clean();
                clean();
                return;
            }
        }
        input_clean();
        clean();
    }

    size_t tura{ 1 };

    do {
        std::print("TURA {}\n\n", tura);

        wait_s(1);

        if (player.hp > player_min_hp && enemy_hp > 0) {
            std::print("Gracz atakuje i zadaje przeciwnikowi {} pkt obrazen!\n", player.hit_power);
            enemy_hp -= player.hit_power;
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::print("Przeciwnikowi zostalo {} hp!\n", enemy_hp);
        } else {
            std::print("Przeciwnikowi zostalo 0 hp!\n");
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::print("\nPrzeciwnik atakuje i zadaje graczowi {} pkt obrazen!\n", enemy_hit_power);
            player.hp -= enemy_hit_power;
            if (player.hp < player_min_hp) {
                player.hp = player_min_hp; 
            }
        }

        wait_s(1);

        if (player.hp > player_min_hp) {
            std::print("Graczowi zostalo {} hp!\n", player.hp);
        } else {
            std::print("Graczowi zostalo 0 hp!\n");
        }

        wait_s(2);
        clean();
        ++tura;

    } while (player.hp > player_min_hp && enemy_hp > 0);

    if (player.hp > enemy_hp) { // PLAYER WIN
        std::print("Zwyciezko z walki wyszedl Gracz!\n\n\n\n");
        mora_random_add_system(500, 2000, player);
        std::print("\n");
        exp_random_add_system(1000, 3000, player);
        std::print("\n");
        loot_system(player);
        ++player.wins;
    } else if (player.hp < enemy_hp) { // ENEMY WIN
        std::print("Zwyciezko z walki wyszedl Przeciwnik!\n");
        std::print("\n\n\nKliknij dowolny przycisk aby kontynuowac\n");
        get();
        clean();
        game_over_screen(player, game);
    } else { // TIE
        std::print("Walka zakonczyla sie remisem!\n\n\n\n");
        mora_random_add_system(500, 1000, player);
        std::print("\n");
        exp_random_add_system(250, 500, player);
        ++player.draws;
    }

    lvl_system(player, game, enemy);

    input_clean();
    std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontunuowac\n");
    get();

    return;
}

void healing_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    if (player.hp != 100) {
        if (player.health_potions > 0) {
            player.health_potions -= 1;
            player.hp = player.max_hp;
            ++player.heal;
        } else {
            clean();
            std::println(stderr, "ERROR: Nie posiadasz mikstur leczenia!");
            wait_s(2);
        }
    } else {
        clean();
        std::println(stderr, "ERROR: Posiadasz pelen poziom zdrowia!");
        wait_s(2);
    }

    return;
}

void lottery_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    while (true) {
        unsigned int choice{};
        unsigned int win_number{ static_cast<unsigned int>(irandom(1, 10)) };
        constexpr unsigned int WIN_REWARD{ 1500 };

        clean();

        std::print(" Mietek: Jaka liczbe od 1 do 10 obstawiasz? : ");
        if (!(std::cin >> choice)) {
            input_clean();
            clean();
            std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
            wait_s(2);
            continue;
        }

        input_clean();

        if (choice < 1 || choice > 10) {
            clean();
            std::println(stderr, " Mietek: Obstaw liczbe od 1 do 10! Chyba wyraznie mowie.");
            wait_s(3);
            continue;
        }

        clean();

        --player.lottery_tickets;

        std::print("\n- Los na loterie x1");

        wait_s(2);

        clean();

        std::print("\n Obstawiona liczba {}\n\n", choice);

        wait_s(3);

        std::print(" Wylosowana liczba: {}\n\n\n", win_number);

        wait_s(1);

        if (choice == win_number) {
            std::print(" Mietek: Nie wierze! Tym razem ci sie udalo, ale nastepnym wygram JA!\n");
            player.mora += WIN_REWARD;

            std::print("\n\n\n+ {} MORA\n", WIN_REWARD);
            std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontunuowac\n");

            get();
            clean();
            return;
        } else {
            std::print(" Mietek: HAHA! I co? Szczescie jest dzis po mojej stronie!\n");
            std::print("\n\n\nKliknij przycisk [ ENTER ] aby kontunuowac\n");

            get();
            clean();
            return;
        }
    }
}