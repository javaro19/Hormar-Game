#include "choice.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "bazar.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"

#include <iostream>
#include <string>
#include <array>
#include <vector>
#include <cctype>

void player_nickname_choice(Player& player) {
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

        if (!(std::cin >> player.nickname)) {
            input_clean();
            std::cerr << "ERROR: Nie udalo siê wczytac danych!\n";
            wait_s(2);
            clean();
            continue;
        }

        if (player.nickname.empty()) {
            input_clean();
            std::cerr << "ERROR: Musisz podac nazwe postaci!\n";
            wait_s(2);
            clean();
            continue;
        }

        if (player.nickname.length() < 3 || player.nickname.length() > 25) {
            input_clean();
            std::cerr << "ERROR: Nazwa musi miec 3-25 znaków!\n";
            wait_s(2);
            clean();
            continue;
        }

        bool valid = true;

        for (auto& c : player.nickname) {
            if (!std::isalpha(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            input_clean();
            std::cerr << "ERROR: Nazwa zawiera niedozwolone znaki!\n";
            wait_s(2);
            clean();
            continue;
        }

        nickname_helper = player.nickname;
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
                player.nickname = "JavarOwO";
                player_account = true;
                break;
            }

            continue;
        }

        if (nickname_helper == "dev") {
            ++special_nick;

            clean();

            if (special_nick == 3) {
                player.nickname = "dev";
                player.hit_power = 987654321;
                player_account = true;
                break;
            }

            continue;
        }

        player_account = true;

    } while (!player_account);
}

bool menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice;

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
        wait_s(2);
        return false;
    }

    input_clean();

    switch (choice) {
    case 1: 
        clean();
        combat_system(player, game, enemy, bprice);
        return true;
    case 2:
        clean();
        healing_menu(player, game, enemy, bprice);
        return true;
    case 3:
        clean();
        equipment(player, game, enemy, bprice);
        return true;
    case 4:
        clean();
        bazar_menu(player, game, enemy, bprice);
        return true;
    case 5:
        clean();
        stats(player, game, enemy, bprice);
        return true;
    case 0:
        clean();
        char exit_choice;
        std::cout << " Na pewno chcesz wyjsc z gry?\n"
            << " Twoje postepy zostana utracone!\n"
            << "           [Y / N]" << std::endl;
        if (!(std::cin >> exit_choice)) {
            input_clean();
            clean();
            std::cerr << "ERROR: Nie udalo sie wczytac danych!\n";
            wait_s(2);
            game_menu(player, game, enemy, bprice);
        }

        if (exit_choice == 'Y' || exit_choice == 'y') {
            clean();
            std::cout << "Dziekujemy za gre w " + game.NAME[0] << "!\n"
                << "Mamy nadzieje ze jeszcze do nas wrocisz :3" << std::endl;
            exit(OK);
            return true;
        }
        else {
            return false;
        }
    case 19062009:
        if (player.nickname == "dev") {
            clean();
            dev_info(player, game, enemy, bprice);
            return true;
        }
        else {
            clean();
            return false;
        }
    case 31:
        player.lottery_tickets += 50;
        return false;
    case 96:
        player.hit_power += 91;
        return false;
    case 159:
        player.hp = player.max_hp;
        return false;
    default:
        clean();
        return false;
    }

    return true;
}

bool healing_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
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
        healing_system(player, game, enemy, bprice);
        return true;
    case 2:
        clean();
        game_menu(player, game, enemy, bprice);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}

bool bazar_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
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
        bazar_smith(player, game, enemy, bprice);
        return true;
    case 2:
        clean();
        bazar_wizard(player, game, enemy, bprice);
        return true;
    case 3:
        clean();
        bazar_tracker(player, game, enemy, bprice);
        return true;
    case 4:
        clean();
        bazar_hustler(player, game, enemy, bprice);
        return true;
    case 5:
        clean();
        bazar_alchemist_potion(player, game, enemy, bprice);
        return true;
    case 0:
        clean();
        game_menu(player, game, enemy, bprice);
        return true;
    default:
        clean();
        return false;
    }

    return true;
}
