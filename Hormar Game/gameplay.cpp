#include "gameplay.hpp"
#include "utils.hpp"
#include "screen.hpp"
#include <iostream>
#include <vector>
#include <string>

void loot_system(std::vector<int>& player_equipment) {
    bool all_slots_full = true;
    std::vector<size_t> empty_slots;

    for (size_t i = 0; i < player_equipment.size(); ++i) {
        if (player_equipment[i] == 0) {
            all_slots_full = false;
            empty_slots.push_back(i);
        }
    }

    if (!all_slots_full && !empty_slots.empty()) {
        size_t random_empty_idx = empty_slots[random(0, empty_slots.size() - 1)];
        player_equipment[random_empty_idx] = random(1, 6);
    }
}


void lvl_system(unsigned int& player_exp, unsigned int& player_lvl, int& player_hit_power, int& enemy_hit_power, unsigned int& chapter) {
    if (player_exp >= 3500) {
        player_lvl += 1;
        player_hit_power += 5;
        enemy_hit_power += 2;
        player_exp -= 3500;

        if (player_lvl == 5) chapter = 2;
        else if (player_lvl == 10) chapter = 3;
        else if (player_lvl >= 15) chapter = 4;
    }
}

void combat_system(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, int& player_hit_power, int& enemy_hit_power, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, int player_uid) {
    int enemy_hp = 100;
    const int player_min_hp = 0;
    const char combat_button = 'X';

    while (true) {
        char player_choice;

        std::cout << "Aktualnie zadac mozesz: " << player_hit_power << " pkt obrazen!" << "\n"
            << "Przeciwnik moze zadac ci " << enemy_hit_power << " pkt obrazen!" << "\n"
            << "Kliknij [ " << combat_button << " ] aby rozpoczac walke" << std::endl;

        if (std::cin >> player_choice) {
            if (player_choice == combat_button) {
                std::cout << "Walka!" << std::endl;
                clean();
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
        std::cout << "Zwyciezko z walki wyszedl Gracz!\n" << std::endl;
        mora_random_add_system(500, 2000, player_mora);
        std::cout << "\n";
        exp_random_add_system(1000, 3000, player_exp);
        loot_system(player_equipment);
    } else if (player_hp < enemy_hp) { // ENEMY WIN
        std::cout << "Zwyciezko z walki wyszedl Przeciwnik!" << std::endl;
        game_over_screen(player_nickname, GAME_NAME, STUDIO);
    }
    else { // DRAW
        std::cout << "Walka zakonczyla sie remisem!\n" << std::endl;
        mora_random_add_system(500, 1000, player_mora);
        std::cout << "\n";
        exp_random_add_system(250, 500, player_exp);
    }

    lvl_system(player_exp, player_lvl, player_hit_power, enemy_hit_power, chapter);

    std::cout << "\n\n\nKliknij dowolny przycisk aby wyjsc" << std::endl;

    std::cin.get();

    input_clean();
    clean();

    game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power, player_exp, player_equipment, player_uid);
}