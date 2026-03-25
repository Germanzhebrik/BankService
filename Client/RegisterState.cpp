#include "RegisterState.h"
#include "UIContext.h"
#include "GuestState.h"
#include <iostream>

void RegisterState::render() {
    std::system("cls");
    std::cout << "=== CREATE NEW ACCOUNT ===\n"
        << "Please fill in the details below.\n"
        << "---------------------------\n";
}

void RegisterState::handleInput(UIContext& context) {
    std::string login, password, confirmPassword, role;
    int roleChoice;

    std::cout << "Enter login: "; std::cin >> login;
    std::cout << "Enter password: "; std::cin >> password;
    std::cout << "Confirm password: "; std::cin >> confirmPassword;

    if (password != confirmPassword) {
        std::cout << "\nERROR: Passwords do not match!\n";
        pause();
        return;
    }

    std::cout << "\nSelect your role:\n1. Client\n2. Manager\n3. Admin\nChoice: ";
    if (!(std::cin >> roleChoice)) {
        clearInput();
        std::cout << "Invalid input.\n";
        pause();
        return;
    }

    if (roleChoice == 1) role = "CLIENT";
    else if (roleChoice == 2) role = "MANAGER";
    else if (roleChoice == 3) role = "ADMIN";
    else {
        std::cout << "Invalid role selected.\n";
        pause();
        return;
    }

    try {
        nlohmann::json response = context.getClient().sendRequest({
            {"action", "register"},
            {"login", login},
            {"password", password},
            {"role", role}
            });

        if (response["status"] == "ok") {
            if (role == "client") std::cout << "\nSUCCESS: Registration complete! Please wait for manager approval (if required).\n";
            else std::cout << "\nSUCCESS: Registration complete!\n";
            context.setState(std::make_unique<GuestState>());
        }
        else {
            std::cout << "\nSERVER ERROR: " << response.value("message", "Registration failed") << "\n";
        }
    }
    catch (const std::exception& e) {
        std::cout << "\nCONNECTION ERROR: " << e.what() << "\n";
    }
    pause();
}

void RegisterState::clearInput() {
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}