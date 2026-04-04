#include "choice.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "exitcodes.hpp"
#include <iostream>
#include <string>
#include <array>
#include <vector>

void player_nickname_choice(std::string& player_nickname, unsigned int& player_hit_power) {
    bool player_account = false;
    std::string nickname_helper;

    const std::array<std::string, 12> banned_nickname = {
        "admin","developer","null",
        "javar","javarek","javaro",
        "system","console","hormar",
        "game","szifu","szifuu",
    };

    size_t special_nick = 0;

    do {
        std::cout << "Podaj nazwe swojej postaci: ";

        if (!(std::cin >> player_nickname)) {
            input_clean();
            std::cerr << "ERROR: Nie udalo siê wczytac danych!\n";
            wait_s(2);
            clean();
            continue;
        }

        if (player_nickname.empty()) {
            std::cerr << "ERROR: Musisz podac nazwe postaci!\n";
            wait_s(2);
            clean();
            continue;
        }

        if (player_nickname.length() < 3 || player_nickname.length() > 25) {
            std::cerr << "ERROR: Nazwa musi mieæ 3-25 znaków!\n";
            wait_s(2);
            clean();
            continue;
        }

        nickname_helper = player_nickname;
        to_lower(nickname_helper);

        bool banned = false;

        for (auto& c : banned_nickname) {
            if (nickname_helper == c) {
                banned = true;
                break;
            }
        }

        if (banned) {
            std::cerr << "ERROR: Nazwa znajduje sie na zakazanej liscie!\n";
            wait_s(2);
            clean();
            continue;
        }

        if (nickname_helper == "javarowo") {
            ++special_nick;

            clean();

            if (special_nick == 3) {
                player_nickname = "JavarOwO";
                player_account = true;
                break;
            }

            continue;
        }

        if (nickname_helper == "dev") {
            ++special_nick;

            clean();

            if (special_nick == 3) {
                player_nickname = "dev";
                player_hit_power = 987654321;
                player_account = true;
                break;
            }

            continue;
        }

        player_account = true;

    } while (!player_account);
}

bool menu_choice(int& player_hp, unsigned int& player_mora, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int chapter, unsigned int player_lvl, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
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
        combat_system(player_hp, player_mora, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, chapter, player_lvl, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 2:
        clean();
        healing_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 3:
        clean();
        equipment(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 4:
        clean();
        bazar_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 5:
        clean();
        stats(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 0:
        clean();
        std::cout << "Dziekujemy za gre w " + GAME_NAME[0] << "!\n"
            << "Mamy nadzieje ze jeszcze do nas wrocisz :3" << std::endl;
        exit(OK);
        return true;
    case 19062009:
        if (player_nickname == "dev") {
            clean();
            dev_info(player_uid, player_nickname, player_mora, player_hp, chapter, player_lvl, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
            return true;
        }
        else {
            clean();
            return false;
        }
    default:
        clean();
        return false;
    }

    return true;
}

bool healing_choice(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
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
        healing_system(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 2:
        clean();
        game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}

bool bazar_choice(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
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
        bazar_smith(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    case 2:
        clean();
        // MAG
        return true;
    case 3:
        clean();
        // TROPICIELKA
        return true;
    case 4:
        clean();
        // SPRZEDAWCA
        return true;
    case 5:
        clean();
        // ALCHEMIK
        return true;
    case 0:
        clean();
        game_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}

bool bazar_smith_choice(unsigned int& player_mora, int& player_hp, unsigned int& chapter, unsigned int& player_lvl, std::string& player_nickname, const std::vector<std::string>& GAME_NAME, const std::string& STUDIO, unsigned int& player_hit_power, unsigned int& enemy_hit_power_base, unsigned int& player_exp, std::vector<int>& player_equipment, unsigned int player_uid, unsigned int player_health_potions, unsigned int& player_matches, unsigned int& player_wins, unsigned int& player_draws, unsigned int& player_heal, unsigned int& player_escape) {
    int choice;
    const int OSTRZE_PRICE = 145, SZTYLET_PRICE = 145;
    size_t sztylet_count = 0, ostrze_count = 0;

    for (auto& slot : player_equipment) {
        switch (slot) {
        case 1:
            sztylet_count += 1;
            break;
        case 5:
            ostrze_count += 1;
            break;
        }
    }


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
    case 0:
        clean();
        bazar_menu(player_mora, player_hp, chapter, player_lvl, player_nickname, GAME_NAME, STUDIO, player_hit_power, enemy_hit_power_base, player_exp, player_equipment, player_uid, player_health_potions, player_matches, player_wins, player_draws, player_heal, player_escape);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}
