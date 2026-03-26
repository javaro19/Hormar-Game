#include "gameplay.hpp"
#include "utils.hpp"
#include "screen.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <vector>
#include <string>

void loot_system(std::vector<int>& player_equipment) {
    bool all_slots_full = true;
    std::vector<size_t> empty_slots;
    const std::vector<std::string> LOOT_ITEMS = { "Sztylet", "Kusza", "Jad Potwora", "Kolczuga", "Ostrze" };

    for (size_t i = 0; i < player_equipment.size(); ++i) {
        if (player_equipment[i] == 0) {
            all_slots_full = false;
            empty_slots.push_back(i);
        }
    }

    if (!all_slots_full && !empty_slots.empty()) {
        size_t random_empty_id = empty_slots[random(0, empty_slots.size() - 1)];
        size_t loot_id = random(1, 5);
        player_equipment[random_empty_id] = loot_id;

        switch (loot_id) {
        case 1:
            std::cout << "+ " << LOOT_ITEMS[0] << " x1" << std::endl;
            break;
        case 2:
            std::cout << "+ " << LOOT_ITEMS[1] << " x1" << std::endl;
            break;
        case 3:
            std::cout << "+ " << LOOT_ITEMS[2] << " x1" << std::endl;
            break;
        case 4:
            std::cout << "+ " << LOOT_ITEMS[3] << " x1" << std::endl;
            break;
        case 5:
            std::cout << "+ " << LOOT_ITEMS[4] << " x1" << std::endl;
            break;
        }
    }
}


void lvl_system(unsigned int& player_exp, unsigned int& player_lvl, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& chapter) {
    if (player_exp >= 3500) {
        player_lvl += 1;
        player_hit_power += 5;
        enemy_hit_power_base += 2;
        player_exp -= 3500;

        if (player_lvl == 5) chapter = 2;
        else if (player_lvl == 10) chapter = 3;
        else if (player_lvl >= 15) chapter = 4;
    }
}

void mora_random_add_system(unsigned int x, unsigned int y, unsigned int& player_mora) {
    int add_mora = 0;

    add_mora = random(x, y);

    std::cout << "+ " << add_mora << " MORA" << std::endl;

    player_mora += add_mora;
}

void exp_random_add_system(unsigned int x, unsigned int y, unsigned int& player_exp) {
    int add_exp = 0;

    add_exp = random(x, y);

    std::cout << "+ " << add_exp << " EXP" << std::endl;

    player_exp += add_exp;
}

void combat_system(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
    int enemy_hp = 100;
    const int player_min_hp = 0;
    const char combat_button = 'X';
    const char escape_button = 'E';
    const std::vector<std::string> enemies = { "Ghul", "Mulus", "Tirgios", "Cerber", "Maddok", "Barbatos", "Naheila", "Oz", "Szkielet", "Szerp" };
    size_t enemy_id = random(0, 9);
    unsigned int enemy_hit_power = enemy_hit_power_base + random(1, 10);

    while (true) {
        char player_choice;

        std::cout << "Przeciwnik: " << enemies[enemy_id] << "\n"
            << "Aktualnie zadac mozesz: " << player_hit_power << " pkt. obrazen!" << "\n"
            << "Przeciwnik moze zadac ci " << enemy_hit_power << " pkt. obrazen!" << "\n\n\n"
            << "Kliknij [ " << combat_button << " ] aby rozpoczac walke" << std::endl
            << "Kliknij [ " << "E" << " ] aby uciec z pola walki" << std::endl;

        if (std::cin >> player_choice) {
            if (player_choice == combat_button) {
                std::cout << "Walka!" << std::endl;
                ++player_matches;
                clean();
                break;
            }
            else if (player_choice == escape_button) {
                std::cout << "Ucieczka!" << std::endl;
                ++player_escape;
                clean();
                game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
                break;
            }
        }
        input_clean();
        clean();
    }

    size_t tura = 1;

    do {
        std::cout << "TURA " << tura << "\n\n";

        wait_s(1);

        if (player_hp > player_min_hp && enemy_hp > 0) {
            std::cout << "Gracz atakuje i zadaje przeciwnikowi " << player_hit_power << " pkt obrazen!" << std::endl;
            enemy_hp -= player_hit_power;
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::cout << "Przeciwnikowi zostalo " << enemy_hp << " hp!" << std::endl;
        }
        else {
            std::cout << "Przeciwnikowi zostalo 0 hp!" << std::endl;
        }

        wait_s(1);

        if (enemy_hp > 0) {
            std::cout << "\nPrzeciwnik atakuje i zadaje graczowi " << enemy_hit_power << " pkt obrazen!" << std::endl;
            player_hp -= enemy_hit_power;
            if (player_hp < player_min_hp) player_hp = player_min_hp;
        }

        wait_s(1);

        if (player_hp > player_min_hp) {
            std::cout << "Graczowi zostalo " << player_hp << " hp!" << std::endl;
        }
        else {
            std::cout << "Graczowi zostalo 0 hp!" << std::endl;
        }

        wait_s(2);
        clean();
        ++tura;

    } while (player_hp > player_min_hp && enemy_hp > 0);

    if (player_hp > enemy_hp) { // PLAYER WIN
        std::cout << "Zwyciezko z walki wyszedl Gracz!\n\n\n" << std::endl;
        mora_random_add_system(500, 2000, player_mora);
        std::cout << "\n";
        exp_random_add_system(1000, 3000, player_exp);
        std::cout << "\n";
        loot_system(player_equipment);
        ++player_wins;
    } else if (player_hp < enemy_hp) { // ENEMY WIN
        std::cout << "Zwyciezko z walki wyszedl Przeciwnik!" << std::endl;
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        std::cin.get();
        input_clean();
        clean();
        game_over_screen(player_nickname, GAME_NAME, STUDIO);
    }
    else { // DRAW
        std::cout << "Walka zakonczyla sie remisem!\n\n\n" << std::endl;
        mora_random_add_system(500, 1000, player_mora);
        std::cout << "\n";
        exp_random_add_system(250, 500, player_exp);
        ++player_draws;
    }

    lvl_system(player_exp, player_lvl, player_hit_power, enemy_hit_power_base, chapter);

    std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

    std::cin.get();

    input_clean();
    clean();

    game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
}

void healing_system(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
    if (player_hp != 100) {
        if (player_health_potions > 0) {
            player_health_potions -= 1;
            player_hp = 100;
            ++player_heal;
        }
        else {
            clean();
            std::cerr << "ERROR: Nie posiadasz leczacych mikstur!" << std::endl;
            wait_s(2);
        }
    }
    else {
        clean();
        std::cerr << "ERROR: Posiadasz pelen poziom zdrowia!" << std::endl;
        wait_s(2);
    }

    healing_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
}