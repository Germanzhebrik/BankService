#include "AdminState.h"
#include "UIContext.h"
#include "GuestState.h"
#include <iostream>

void AdminState::render() {
    std::system("cls");
    std::cout << "=== SYSTEM ADMINISTRATOR ===\n"
        << "1. View All System Logs (Actions)\n"
        << "2. View All Transactions\n"
        << "3. Rollback Transaction\n"
        << "4. Undo Account Block\n"
        << "5. Remove User from System\n"
        << "0. Logout\n"
        << "Choice: ";
}

void AdminState::handleInput(UIContext& context) {
    int choice;
    if (!(std::cin >> choice)) { clearInput(); return; }

    switch (choice) {
    case 1: showLogs(context); break;
    case 2: showTransactions(context); break;
    case 3: rollback(context); break;
    case 4: unblock(context); break;
    case 5: deleteUser(context); break;
    case 0: context.setState(std::make_unique<GuestState>()); return;
    default: std::cout << "Invalid choice!\n"; break;
    }
    pause();
}

void AdminState::showLogs(UIContext& context) {
    auto res = context.getClient().sendRequest({ {"action", "admin_get_logs"} });
    std::cout << "\n--- SYSTEM ACTIVITY LOGS ---\n";
    for (const auto& log : res["data"])
        std::cout << "[User: " << log["userId"] << "] Action: " << log["action"] << "\n";
}

void AdminState::showTransactions(UIContext& context) {
    auto res = context.getClient().sendRequest({ {"action", "admin_get_transactions"} });
    std::cout << "\n--- ALL TRANSACTIONS ---\n";
    for (const auto& tx : res["data"])
        std::cout << "ID: " << tx["id"] << " | " << tx["from"] << " -> " << tx["to"]
        << " | Amt: " << tx["amount"] << " | Type: " << tx["type"] << "\n";
}

void AdminState::rollback(UIContext& context) {
    std::string txId;
    std::cout << "Enter Transaction ID to ROLLBACK: "; std::cin >> txId;
    auto res = context.getClient().sendRequest({ {"action", "admin_rollback_tx"}, {"txId", txId} });
    handleResponse(res);
}

void AdminState::unblock(UIContext& context) {
    std::string accId;
    std::cout << "Enter Account ID to UNDO block: "; std::cin >> accId;
    auto res = context.getClient().sendRequest({ {"action", "admin_undo_block"}, {"accountId", accId} });
    handleResponse(res);
}

void AdminState::deleteUser(UIContext& context) {
    std::string uId;
    std::cout << "Enter User ID to PERMANENTLY REMOVE: "; std::cin >> uId;
    auto res = context.getClient().sendRequest({ {"action", "admin_remove_user"}, {"userId", uId} });
    handleResponse(res);
}

void AdminState::handleResponse(const nlohmann::json& res) {
    if (res["status"] == "ok") std::cout << "DONE: Action executed successfully.\n";
    else std::cout << "CRITICAL ERROR: " << res.value("message", "Operation failed") << "\n";
}

void AdminState::clearInput() { std::cin.clear(); std::cin.ignore(256, '\n'); }