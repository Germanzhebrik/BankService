#include "ClientState.h"
#include "UIContext.h"
#include "GuestState.h"
#include <iostream>

void ClientState::render() {
    std::system("cls");
    std::cout << "=== CLIENT PERSONAL CABINET ===\n"
        << "1. View all system banks\n"
        << "2. Account management\n"
        << "3. Deposit management\n"
        << "4. Enterprise & Salary projects\n"
        << "0. Logout\n"
        << "Choice: ";
}

void ClientState::handleInput(UIContext& context) {
    int choice;
    if (!(std::cin >> choice)) {
        std::cout << "Invalid input! Please enter a number.\n";
        clearInput();
        pause();
        return;
    }

    switch (choice) {
    case 1: showAllBanks(context); break;
    case 2: manageAccounts(context); break;
    case 3: manageDeposits(context); break;
    case 4: manageEnterprises(context); break;
    case 0:
        std::cout << "Logging out...\n";
        context.setState(std::make_unique<GuestState>());
        return;
    default:
        std::cout << "Invalid choice!\n";
        break;
    }
    pause();
}

void ClientState::executeTransfer(UIContext& context) {
    printMyAccounts(context);
    printMyDeposits(context);

    std::string from, to;
    double amt;

    std::cout << "\n--- TRANSFER ---" << std::endl;
    std::cout << "Source ID (Account/Deposit): "; std::cin >> from;
    std::cout << "Target ID (Account/Deposit): "; std::cin >> to;
    std::cout << "Amount: "; std::cin >> amt;

    auto res = context.getClient().sendRequest({
        {"action", "client_transfer"},
        {"fromId", from},
        {"toId", to},
        {"amount", amt}
        });

    handleResponse(res);
}

void ClientState::handleResponse(const nlohmann::json& res) {
    if (res.empty()) return;
    if (res.at("status") == "ok") {
        std::cout << "SUCCESS: Operation completed.\n";
    }
    else {
        std::cout << "SERVER ERROR: " << res.at("message").get<std::string>() << "\n";
    }
}

void ClientState::showAllBanks(UIContext& context) {
    auto response = context.getClient().sendRequest({ {"action", "client_get_banks"} });

    std::cout << "\n--- SYSTEM BANKS LIST ---\n";
    if (response.contains("data") && !response["data"].empty()) {
        for (const auto& b : response["data"]) {
            std::cout << "ID: " << b["id"] << " | " << b["name"]
                << " [Rate: " << b["rate"] << "%]\n";
        }
    }
    else {
        std::cout << "No banks available.\n";
    }
}

void ClientState::manageAccounts(UIContext& context) {
    std::cout << "\n1. Open Account\n2. Close Account\n3. Transfer\n4. Transaction History\n5. View accounts\n0. Back\nChoice: ";
    int act;
    if (!(std::cin >> act) || act == 0) { clearInput(); return; }

    nlohmann::json res;
    if (act == 1) {
        showAllBanks(context);
        std::string bId;
        std::cout << "Enter Bank ID: ";
        std::cin >> bId;
        res = context.getClient().sendRequest({ {"action", "client_open_account"}, {"bankId", bId} });
    }
    else if (act == 2) {
        printMyAccounts(context);
        std::string accId;
        std::cout << "Enter Account ID to CLOSE: ";
        std::cin >> accId;
        res = context.getClient().sendRequest({ {"action", "client_close_account"}, {"accountId", accId} });
    }
    else if (act == 3) {
        executeTransfer(context);
        return;
    }
    else if (act == 4) {
        showHistory(context);
        return;
    }
    else if (act == 5) {
        printMyAccounts(context);
        return;
    }
    handleResponse(res);
}

void ClientState::manageDeposits(UIContext& context) {
    std::cout << "\n1. Create Deposit\n2. Close Deposit\n3. Transfer\n4. View all deposits\n0. Back\nChoice: ";
    int act;
    if (!(std::cin >> act) || act == 0) { clearInput(); return; }

    nlohmann::json res;
    if (act == 1) {
        showAllBanks(context);
        std::string bId; double amt;
        std::cout << "Bank ID: "; std::cin >> bId;
        std::cout << "Amount: "; std::cin >> amt;
        res = context.getClient().sendRequest({
            {"action", "client_open_deposit"}, {"bankId", bId}, {"amount", amt}
            });
    }
    else if (act == 2) {
        printMyDeposits(context);
        std::string depId; std::cout << "Enter Deposit ID to CLOSE: "; std::cin >> depId;
        res = context.getClient().sendRequest({ {"action", "client_close_deposit"}, {"depositId", depId} });
    }
    else if (act == 3) {
        executeTransfer(context);
        return;
    }
    else if (act == 4) {
        printMyDeposits(context);
        return;
    }
    handleResponse(res);
}

void ClientState::manageEnterprises(UIContext& context) {
    std::cout << "\n1. View Enterprises\n2. Apply for Salary Project\n3. Claim Salary\n0. Back\nChoice: ";
    int act;
    if (!(std::cin >> act) || act == 0) { clearInput(); return; }

    if (act == 1) {
        auto response = context.getClient().sendRequest({ {"action", "client_get_enterprises"} });
        std::cout << "\n--- AVAILABLE ENTERPRISES ---\n";
        for (const auto& e : response["data"])
            std::cout << "ID: " << e["id"] << " | " << e["name"] << " | Salary: " << e["salary"] << "\n";
    }
    else if (act == 2) {
        std::string eId; std::cout << "Enter Enterprise ID: "; std::cin >> eId;
        auto res = context.getClient().sendRequest({ {"action", "client_request_salary"}, {"enterpriseId", eId} });
        handleResponse(res);
    }
    else if (act == 3) {
        printMyAccounts(context);
        std::string reqId, accId;
        std::cout << "Enter Salary Request ID: "; std::cin >> reqId;
        std::cout << "Enter Target Account ID: "; std::cin >> accId;
        auto res = context.getClient().sendRequest({
            {"action", "client_claim_salary"}, {"requestId", reqId}, {"targetAccId", accId}
            });
        handleResponse(res);
    }
}

void ClientState::printMyAccounts(UIContext& context) {
    auto response = context.getClient().sendRequest({ {"action", "client_get_my_accounts"} });
    std::cout << "\n--- YOUR ACCOUNTS ---\n";
    for (const auto& a : response["data"]) {
        if (!a["closed"]) {
            std::cout << "ID: " << a["id"] << " | Balance: " << a["balance"]
                << " | Status: " << (a["blocked"] ? "LOCKED" : "ACTIVE") << "\n";
        }
    }
}

void ClientState::printMyDeposits(UIContext& context) {
    auto response = context.getClient().sendRequest({ {"action", "client_get_my_deposits"} });
    std::cout << "\n--- YOUR DEPOSITS ---\n";
    for (const auto& d : response["data"]) {
        if (!d["closed"]) {
            std::cout << "ID: " << d["id"] << " | Amount: " << d["amount"]
                << " | Rate: " << d["rate"] << "% | Status: " << (d["blocked"] ? "LOCKED" : "ACTIVE") << "\n";
        }
    }
}

void ClientState::showHistory(UIContext& context) {
    auto response = context.getClient().sendRequest({ {"action", "client_get_history"} });
    std::cout << "\n--- TRANSACTION HISTORY ---\n";
    for (const auto& tx : response["data"])
        std::cout << "From: " << tx["from"] << " -> To: " << tx["to"] << " | Amt: " << tx["amount"] << "\n";
}

void ClientState::clearInput() {
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}