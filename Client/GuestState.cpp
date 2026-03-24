#include "GuestState.h"
#include "UIContext.h"
#include "LoginState.h"
#include "RegisterState.h"
#include <iostream>

void GuestState::render() {
    std::system("cls");
    std::cout << "=== Banking service ===\n";
    std::cout << "1. Login system\n";
    std::cout << "2. Registration\n";
    std::cout << "0. Quit\n";
    std::cout << "Choice: ";
}

void GuestState::handleInput(UIContext& context) {
    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(256, '\n');
        return;
    }
    switch (choice) {
    case 1:
        context.setState(std::make_unique<LoginState>());
        break;
    case 2:
        context.setState(std::make_unique<RegisterState>());
        break;
    case 0:
        context.stop();
        break;
    default:
        std::cout << "Incorrect choice.\n";
        pause();
        break;
    }
}