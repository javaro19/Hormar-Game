// Copyright (C) 2026 Amelia Misiek (Mela)
// SPDX-License-Identifier: GPL-3.0-or-later

#include "choice.hpp"
#include "utils.hpp"
#include "gameplay.hpp"
#include "bazar.hpp"
#include "exitcodes.hpp"
#include "objects.hpp"
#include "screen.hpp"

#include <iostream>
#include <string>
#include <array>
#include <cctype>
#include <string_view>
#include <cstdlib>
#include <cstddef>
#include <print>
#include <cstdio>
#include <algorithm>

void player_nickname_choice(Player& player) {
    constexpr std::array<std::string_view, 145> banned_nicknames = {
        "admin", "anal", "anonymous", "array", "ashole",
        "async", "bash", "bitch", "boobs", "boobies",
        "bot", "buffer", "child", "children", "chuj",
        "chujek", "class", "console", "cplusplus", "cpp",
        "cunt", "cwel", "debil", "default", "developer",
        "dick", "drop", "dummy", "dziwka", "epstein",
        "erotic", "error", "escort", "exit", "exploit",
        "fag", "faggot", "failed", "fetish", "file",
        "fuck", "function", "game", "gamemaster", "gcc",
        "git", "gm", "guest", "helt", "hentai",
        "hitler", "hormar", "horny", "host", "idiota",
        "israel", "jebac", "kid", "kids", "kurwa",
        "kutas", "lambda", "licence", "linux", "loading",
        "main", "memory", "menda", "menu", "milf",
        "mod", "moderator", "nameless", "nazi", "netanjahu",
        "nick", "nickname", "nigga", "nigger", "none", 
        "nsfw", "nude", "nudes", "null", "nullpointer",
        "object", "orgasm", "owner", "paused", "pedal",
        "penis", "pierdol", "pizda", "player", "pointer",
        "porn", "porno", "powershell", "prostitute", "pussy",
        "quit", "restart", "retard", "return", "root",
        "sample", "select", "server", "settings", "sex",
        "shit", "skurwiel", "slut", "spierdalaj", "sql",
        "stalin", "stream", "string", "struct", "stripper",
        "success", "sudo", "suka", "support", "system",
        "szifu", "szifuu", "szmata", "temp", "temporary",
        "test", "tester", "testing", "thread", "uid",
        "undefined", "unknown", "user", "utils", "vagina",
        "vector", "void", "whore", "windows", "wsl"
    };

    while(true) {
        console_clear();

        std::print(
            "========================================\n"
            "          TWORZENIE POSTACI            \n"
            "========================================\n"
            " Podaj imię swojej postaci:\n\n"
            "----------------------------------------\n"
            " > "
        );

        show_console_cursor();
        if (!(std::cin >> player.nickname)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało sie wczytać danych!");
            wait_s(3);
            continue;
        }

        hide_console_cursor();
        input_clear();
        trim(player.nickname);

        if (player.nickname.empty()) {
            console_clear();
            std::println(stderr, "BŁĄD: Musisz podać imię postaci!");
            wait_s(3);
            continue;
        }

        if (player.nickname.length() < 3 || player.nickname.length() > 25) {
            console_clear();
            std::println(stderr, "BŁĄD: Imię musi posiadać od 3 do 25 znaków!");
            wait_s(3);
            continue;
        }

        const bool all_characters_is_alpha{ std::ranges::all_of(player.nickname, [](unsigned char c) {
            return std::isalpha(c);
        }) };

        if (!all_characters_is_alpha) {
            console_clear();
            std::println(stderr, "BŁĄD: Imię zawiera niedozwolone znaki!");
            wait_s(3);
            continue;
        }

        std::string nickname_helper{ player.nickname };
        to_lower(nickname_helper);

        const bool banned{ std::ranges::contains(banned_nicknames, nickname_helper) };

        if (banned) {
            console_clear();
            std::println(stderr, "BŁĄD: Imię znajduje się na zakazanej liście!");
            wait_s(3);
            continue;
        }

        break;
    }
}

void player_gender_choice(Player& player) {
    while (true) {
        console_clear();
        int choice{};

        std::print("========================================\n"
            "          TWORZENIE POSTACI            \n"
            "========================================\n"
            " Wybierz płeć swojej postaci:\n\n"
            "   [1] Kobieta\n"
            "   [2] Mężczyzna\n\n"
            "----------------------------------------\n"
            " > "
        );

        show_console_cursor();
        if (!(std::cin >> choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            continue;
        }

        hide_console_cursor();
        input_clear();

        switch (choice) {
        case 1:
            player.gender = Gender::FEMALE;
            break;
        case 2:
            player.gender = Gender::MALE;
            break;
        default:
            console_clear();
            std::println(stderr, "BŁĄD: Wybierz jedną z dostępnych opcji!");
            wait_s(2);
            continue;
        }

        break;
    }
}

void menu_choice(Player& player, Game& game, Enemy& enemy, BazarPrice bprice) {
    int choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(3);
        return;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1: 
        console_clear();
        combat_system(player, game, enemy);
        return;
    case 2:
        console_clear();
        healing_menu(player);
        return;
    case 3:
        console_clear();
        equipment(player);
        return;
    case 4:
        console_clear();
        bazar_menu(player, bprice);
        return;
    case 5:
        console_clear();
        stats(player, game);
        return;
    case 0: {
        console_clear();
        char exit_choice{};
        std::print("========================================\n"
            "             WYJŚCIE Z GRY              \n"
            "========================================\n"
            " Na pewno chcesz wyjść z gry?\n"
            " Twoje postępy zostaną utracone!\n\n"
            "   [ Y ] Tak      [ N ] Nie\n\n"
            "----------------------------------------\n"
            " > "
        );
        show_console_cursor();
        if (!(std::cin >> exit_choice)) {
            clear_all();
            std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
            wait_s(2);
            return;
        }

        hide_console_cursor();
        input_clear();

        if (exit_choice == 'Y' || exit_choice == 'y') {
            console_clear();
            std::println(
                "\n Dziękujemy za grę w {}!\n"
                " Mamy nadzieję, że jeszcze do nas wrócisz :3",
                game.NAME[0]
            );
            get();
            show_console_cursor();
            exit(OK);
            return;
        } else {
            return;
        }
    }
    case 19062009:
        if (player.nickname == "Melka") {
            console_clear();
            dev_info(player, game);
            return;
        } else {
            console_clear();
            return;
        }
    case 31:
        player.lottery_tickets += 50;
        return;
    case 96:
        player.hit_power += 96;
        return;
    case 159:
        player.hp = player.max_hp;
        return;
    case 19:
        player.mora += 19000;
        return;
    default:
        console_clear();
        return;
    }

    return;
}

bool healing_choice(Player& player) {
    int choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        healing_system(player);
        return false;
    case 2:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}

bool bazar_choice(Player& player, BazarPrice bprice) {
    int choice{};

    show_console_cursor();
    if (!(std::cin >> choice)) {
        clear_all();
        std::println(stderr, "BŁĄD: Nie udało się wczytać danych!");
        wait_s(2);
        return false;
    }

    hide_console_cursor();
    input_clear();

    switch (choice) {
    case 1:
        console_clear();
        bazar_smith(player, bprice);
        return false;
    case 2:
        console_clear();
        bazar_wizard(player, bprice);
        return false;
    case 3:
        console_clear();
        bazar_tracker(player, bprice);
        return false;
    case 4:
        console_clear();
        bazar_hustler(player, bprice);
        return false;
    case 5:
        console_clear();
        bazar_alchemist_potion(player, bprice);
        return false;
    case 0:
        console_clear();
        return true;
    default:
        console_clear();
        return false;
    }

    return false;
}