#   include "choice.hpp"
#   include "utils.hpp"
#   include "gameplay.hpp"
#   include "bazar.hpp"
#   include "exitcodes.hpp"
#   include "objects.hpp"
#   include "screen.hpp"

#   include <iostream>
#   include <string>
#   include <array>
#   include <cctype>
#   include <string_view>
#   include <cstdlib>
#   include <cstddef>
#   include <print>
#   include <cstdio>
#   include <algorithm>

void player_nickname_choice(Player& player) {
    bool player_account{ false };

    constexpr std::array<std::string_view, 10> banned_nickname = {
        "admin","developer","null",
        "system","console","hormar",
        "game","szifu","szifuu",
        "root",
    };

    size_t special_nick{ 0 };

    do {
        std::print("Podaj nazwe swojej postaci: ");

        if (!(std::cin >> player.nickname)) {
            input_clean();
            std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
            wait_s(2);
            clean();
            continue;
        }

        input_clean();

        trim(player.nickname);

        if (player.nickname.empty()) {
            std::println(stderr, "ERROR: Musisz podac nazwe postaci!");
            wait_s(2);
            clean();
            continue;
        }

        if (player.nickname.length() < 3 || player.nickname.length() > 25) {
            std::println(stderr, "ERROR: Nazwa musi miec 3-25 znakow!");
            wait_s(2);
            clean();
            continue;
        }

        const bool all_characters_is_alpha{ std::ranges::all_of(player.nickname, [](unsigned char c) {
            return std::isalpha(c);
        }) };

        if (!all_characters_is_alpha) {
            std::println(stderr, "ERROR: Nazwa zawiera niedozwolone znaki!");
            wait_s(2);
            clean();
            continue;
        }

        std::string nickname_helper{ player.nickname };
        to_lower(nickname_helper);

        const bool banned{ std::ranges::contains(banned_nickname, nickname_helper) };

        if (banned) {
            std::println(stderr, "ERROR: Nazwa znajduje sie na zakazanej liscie!");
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

void menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return;
    }

    input_clean();

    switch (choice) {
    case 1: 
        clean();
        combat_system(player, game, enemy, bprice);
        return;
    case 2:
        clean();
        healing_menu(player, game, enemy, bprice);
        return;
    case 3:
        clean();
        equipment(player, game, enemy, bprice);
        return;
    case 4:
        clean();
        bazar_menu(player, game, enemy, bprice);
        return;
    case 5:
        clean();
        stats(player, game, enemy, bprice);
        return;
    case 0: {
        clean();
        char exit_choice{};
        std::print(
            " Na pewno chcesz wyjsc z gry?\n"
            " Twoje postepy zostana utracone!\n"
            "           [Y / N]\n"
        );
        if (!(std::cin >> exit_choice)) {
            input_clean();
            clean();
            std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
            wait_s(2);
            return;
        }

        input_clean();

        if (exit_choice == 'Y' || exit_choice == 'y') {
            clean();
            std::println(
                "Dziekujemy za gre w {}!\n"
                "Mamy nadzieje ze jeszcze do nas wrocisz :3",
                game.NAME[0]
            );
            get();
            exit(OK);
            return;
        } else {
            return;
        }
    }
    case 19062009:
        if (player.nickname == "dev" || player.nickname == "Lumi") {
            clean();
            dev_info(player, game, enemy, bprice);
            return;
        } else {
            clean();
            return;
        }
    case 31:
        player.lottery_tickets += 50;
        return;
    case 96:
        player.hit_power += 91;
        return;
    case 159:
        player.hp = player.max_hp;
        return;
    default:
        clean();
        return;
    }

    return;
}

bool healing_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return false;
    }

    input_clean();

    switch (choice) {
    case 1:
        clean();
        healing_system(player, game, enemy, bprice);
        return false;
    case 2:
        clean();
        return true;
    default:
        clean();
        return false;
    }

    return false;
}

bool bazar_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    if (!(std::cin >> choice)) {
        input_clean();
        clean();
        std::println(stderr, "ERROR: Nie udalo sie wczytac danych!");
        wait_s(2);
        return false;
    }

    input_clean();

    switch (choice) {
    case 1:
        clean();
        bazar_smith(player, game, enemy, bprice);
        return false;
    case 2:
        clean();
        bazar_wizard(player, game, enemy, bprice);
        return false;
    case 3:
        clean();
        bazar_tracker(player, game, enemy, bprice);
        return false;
    case 4:
        clean();
        bazar_hustler(player, game, enemy, bprice);
        return false;
    case 5:
        clean();
        bazar_alchemist_potion(player, game, enemy, bprice);
        return false;
    case 0:
        clean();
        return true;
    default:
        clean();
        return false;
    }

    return false;
}