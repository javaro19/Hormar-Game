#include "gameplay.hpp"
#include "utils.hpp"
#include "screen.hpp"
#include "objects.hpp"
#include "exitcodes.hpp"
#include "bazar.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <array>

void loot_system(Player& player) {
    bool all_slots_full = true;
    std::vector<size_t> empty_slots;
    const std::vector<std::string> LOOT_ITEMS = { "Sztylet", "Kusza", "Jad Potwora", "Kolczuga", "Ostrze" };

    for (size_t i = 0; i < player.equipment.size(); ++i) {
        if (player.equipment[i] == 0) {
            all_slots_full = false;
            empty_slots.push_back(i);
        }
    }

    if (!all_slots_full && !empty_slots.empty()) {
        size_t random_empty_id = empty_slots[random(0, empty_slots.size() - 1)];
        size_t loot_id = random(1, 5);
        player.equipment[random_empty_id] = loot_id;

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

void lvl_system(Player& player, Game& game, Enemy& enemy) {
    if (player.exp >= 3500) {
        player.lvl += 1;
        player.hit_power += 5;
        enemy.hit_power_base += 5;
        player.mora += 1500;
        player.exp -= 3500;

        if (player.lvl == 5) game.chapter = 2;
        else if (player.lvl == 10) game.chapter = 3;
        else if (player.lvl >= 15) game.chapter = 4;
    }
}

void mora_random_add_system(unsigned int x, unsigned int y, Player& player) {
    int add_mora = 0;

    add_mora = random(x, y);

    std::cout << "+ " << add_mora << " MORA" << std::endl;

    player.mora += add_mora;
}

void exp_random_add_system(unsigned int x, unsigned int y, Player& player) {
    int add_exp = 0;

    add_exp = random(x, y);

    std::cout << "+ " << add_exp << " EXP" << std::endl;

    player.exp += add_exp;
}

void combat_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int enemy_hp = 100;
    const int player_min_hp = 0;
    const std::array<char, 2> COMBAT_BUTTON = { 'X', 'x' };
    const std::array<char, 2> ESCAPE_BUTTON = { 'E', 'e' };
    size_t enemy_id = random(0, 9);
    unsigned int enemy_hit_power = enemy.hit_power_base + random(1, 10);

    while (true) {
        char player_choice;

        std::cout << "Przeciwnik: " << enemy.ENEMIES_LIST[enemy_id] << "\n"
            << "Aktualnie zadac mozesz: " << player.hit_power << " pkt. obrazen!" << "\n"
            << "Przeciwnik moze zadac ci " << enemy_hit_power << " pkt. obrazen!" << "\n\n\n"
            << "Kliknij [ " << COMBAT_BUTTON[0] << " ] aby rozpoczac walke" << std::endl
            << "Kliknij [ " << ESCAPE_BUTTON[0] << " ] aby uciec z pola walki" << std::endl;

        if (std::cin >> player_choice) {
            if (player_choice == COMBAT_BUTTON[0] || player_choice == COMBAT_BUTTON[1]) {
                std::cout << "Walka!" << std::endl;
                ++player.matches;
                clean();
                break;
            }
            else if (player_choice == ESCAPE_BUTTON[0] || player_choice == ESCAPE_BUTTON[1]) {
                std::cout << "Ucieczka!" << std::endl;
                ++player.escape;
                clean();
                game_menu(player, game, enemy, bprice);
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

        if (player.hp > player_min_hp && enemy_hp > 0) {
            std::cout << "Gracz atakuje i zadaje przeciwnikowi " << player.hit_power << " pkt obrazen!" << std::endl;
            enemy_hp -= player.hit_power;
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
            player.hp -= enemy_hit_power;
            if (player.hp < player_min_hp) player.hp = player_min_hp;
        }

        wait_s(1);

        if (player.hp > player_min_hp) {
            std::cout << "Graczowi zostalo " << player.hp << " hp!" << std::endl;
        }
        else {
            std::cout << "Graczowi zostalo 0 hp!" << std::endl;
        }

        wait_s(2);
        clean();
        ++tura;

    } while (player.hp > player_min_hp && enemy_hp > 0);

    if (player.hp > enemy_hp) { // PLAYER WIN
        std::cout << "Zwyciezko z walki wyszedl Gracz!\n\n\n" << std::endl;
        mora_random_add_system(500, 2000, player);
        std::cout << "\n";
        exp_random_add_system(1000, 3000, player);
        std::cout << "\n";
        loot_system(player);
        ++player.wins;
    } else if (player.hp < enemy_hp) { // ENEMY WIN
        std::cout << "Zwyciezko z walki wyszedl Przeciwnik!" << std::endl;
        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;
        std::cin.get();
        input_clean();
        clean();
        game_over_screen(player, game);
    }
    else { // DRAW
        std::cout << "Walka zakonczyla sie remisem!\n\n\n" << std::endl;
        mora_random_add_system(500, 1000, player);
        std::cout << "\n";
        exp_random_add_system(250, 500, player);
        ++player.draws;
    }

    lvl_system(player, game, enemy);

    std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

    std::cin.get();

    input_clean();
    clean();

    game_menu(player, game, enemy, bprice);
}

void healing_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    if (player.hp != 100) {
        if (player.health_potions > 0) {
            player.health_potions -= 1;
            player.hp = player.max_hp;
            ++player.heal;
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

    healing_menu(player, game, enemy, bprice);
}

void lottery_system(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    unsigned int choice;
    unsigned int win_number = random(1, 10);
    const unsigned int WIN_REWAND = 1500;

    clean();

    std::cout << " Mietek: Jaka liczbe od 1 do 10 obstawiasz? : ";
    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        lottery_system(player, game, enemy, bprice);
    }

    if (choice < 1 || choice > 10) {
        input_clean();
        clean();
        std::cerr << " Mietek: Obstaw liczbe od 1 do 10! Chyba wyraznie mowie.\n";
        wait_s(2);
        lottery_system(player, game, enemy, bprice);
    }

    clean();

    --player.lottery_tickets;

    std::cout << "\n- Los na loterie x1";

    wait_s(2);

    clean();

    std::cout << "\n Obstawiona liczba: " << choice << "\n\n";

    wait_s(3);

    std::cout << " Wylosowana liczba: " << win_number << "\n\n\n";

    wait_s(1);

    if (choice == win_number) {
        std::cout << " Mietek: Nie wierze! Tym razem ci sie udalo, ale nastepnym wygram JA!" << std::endl;

        player.mora += WIN_REWAND;

        std::cout << "\n\n\n+ " << WIN_REWAND << " MORA" << std::endl;

        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

        std::cin.get();

        input_clean();
        clean();

        bazar_hustler(player, game, enemy, bprice);
    }
    else {
        std::cout << " Mietek: HAHA! I co? Szczescie jest dzis po mojej stronie!" << std::endl;

        std::cout << "\n\n\nKliknij dowolny przycisk aby kontynuowac" << std::endl;

        std::cin.get();

        input_clean();
        clean();

        bazar_hustler(player, game, enemy, bprice);
    }

    bazar_hustler(player, game, enemy, bprice);
}