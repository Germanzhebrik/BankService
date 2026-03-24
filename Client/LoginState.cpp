#include "LoginState.h"
#include "UIContext.h"
#include "ClientState.h"
#include "ManagerState.h"
#include "AdminState.h"
#include "GuestState.h"
#include <iostream>

void LoginState::render() {
    std::system("cls");
    std::cout << "===========================\n"
        << "      LOGIN TO SYSTEM      \n"
        << "===========================\n"
        << "Enter '0' as login to go back.\n"
        << "---------------------------\n";
}

void LoginState::handleInput(UIContext& context) {
    std::string login, password;
    std::cout << "Login: ";
    std::cin >> login;

    if (login == "0") {
        context.setState(std::make_unique<GuestState>());
        return;
    }

    std::cout << "Password: ";
    std::cin >> password;

    try {
        nlohmann::json response = context.getClient().sendRequest({
            {"action", "login"},
            {"login", login},
            {"password", password}
            });

        if (response.at("status") == "ok") {
            auto userData = response.at("data");
            std::string roleStr = userData.at("role").get<std::string>();
            std::string userId = userData.at("userId").get<std::string>();

            context.setSession(userId, roleStr);
            std::cout << "\n[SUCCESS] Access granted! Welcome, " << login << ".\n";
            pause();

            if (roleStr == "CLIENT") context.setState(std::make_unique<ClientState>());
            else if (roleStr == "MANAGER") context.setState(std::make_unique<ManagerState>());
            else if (roleStr == "ADMIN") context.setState(std::make_unique<AdminState>());
            else {
                std::cout << "[ERROR] System error: Unknown role '" << roleStr << "'.\n";
                context.setState(std::make_unique<GuestState>());
            }
        }
        else {
            std::cout << "\n[LOGIN FAILED] " << response.value("message", "Invalid credentials.") << "\n";
            pause();
            context.setState(std::make_unique<GuestState>());
        }
    }
    catch (const std::exception& e) {
        std::cout << "\n[NETWORK ERROR] " << e.what() << "\n";
        pause();
        context.setState(std::make_unique<GuestState>());
    }
}

void LoginState::clearInput() {
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}