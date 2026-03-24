#include "ManagerState.h"
#include "UIContext.h"
#include "GuestState.h"
#include <iostream>

void ManagerState::render() {
    std::system("cls");
    std::cout << "=== MANAGER PANEL ===\n"
        << "1. Approve Client Registrations\n"
        << "2. Manage Enterprises & Employees\n"
        << "3. Approve Salary Requests\n"
        << "4. Lock/Unlock Accounts & Deposits\n"
        << "5. View Client Transaction History\n"
        << "0. Logout\n"
        << "Choice: ";
}

void ManagerState::handleInput(UIContext& context) {
    int choice;
    if (!(std::cin >> choice)) { clearInput(); return; }

    switch (choice) {
    case 1: approveClients(context); break;
    case 2: manageEnterprises(context); break;
    case 3: approveSalaries(context); break;
    case 4: manageLocks(context); break;
    case 5: viewClientHistory(context); break;
    case 0: context.setState(std::make_unique<GuestState>()); return;
    default: std::cout << "Invalid choice!\n"; break;
    }
    pause();
}

void ManagerState::approveClients(UIContext& context) {
    auto res = context.getClient().sendRequest({ {"action", "manager_get_pending_clients"} });
    std::cout << "\n--- PENDING REGISTRATIONS ---\n";
    for (const auto& c : res["data"])
        std::cout << "ID: " << c["id"] << " | Login: " << c["login"] << "\n";

    std::string clientId;
    std::cout << "Enter Client ID to approve (or 0 to cancel): "; std::cin >> clientId;
    if (clientId != "0") {
        auto approveRes = context.getClient().sendRequest({ {"action", "manager_approve_client"}, {"clientId", clientId} });
        handleResponse(approveRes);
    }
}

void ManagerState::manageEnterprises(UIContext& context) {
    std::cout << "\n1. List Enterprises\n2. Add Employee\n3. Remove Employee\n0. Back\nChoice: ";
    int act; std::cin >> act;
    if (act == 1) {
        auto res = context.getClient().sendRequest({ {"action", "manager_get_enterprises"} });
        for (const auto& e : res["data"]) std::cout << "ID: " << e["id"] << " | Name: " << e["name"] << "\n";
    }
    else if (act == 2 || act == 3) {
        std::string eId, cId;
        std::cout << "Enterprise ID: "; std::cin >> eId;
        std::cout << "Client ID: "; std::cin >> cId;
        std::string action = (act == 2) ? "manager_add_employee" : "manager_remove_employee";
        auto res = context.getClient().sendRequest({ {"action", action}, {"enterpriseId", eId}, {"clientId", cId} });
        handleResponse(res);
    }
}

void ManagerState::approveSalaries(UIContext& context) {
    std::string reqId;
    std::cout << "Enter Salary Request ID to approve: "; std::cin >> reqId;
    auto res = context.getClient().sendRequest({ {"action", "manager_approve_salary"}, {"requestId", reqId} });
    handleResponse(res);
}

void ManagerState::manageLocks(UIContext& context) {
    std::string targetId;
    bool block;
    std::cout << "Enter Account/Deposit ID: "; std::cin >> targetId;
    std::cout << "Action (1 to LOCK, 0 to UNLOCK): "; std::cin >> block;
    auto res = context.getClient().sendRequest({ {"action", "manager_set_lock"}, {"targetId", targetId}, {"blocked", block} });
    handleResponse(res);
}

void ManagerState::viewClientHistory(UIContext& context) {
    std::string cId;
    std::cout << "Enter Client ID: "; std::cin >> cId;
    auto res = context.getClient().sendRequest({ {"action", "manager_get_client_history"}, {"clientId", cId} });
    std::cout << "\n--- TRANSACTION HISTORY ---\n";
    for (const auto& tx : res["data"])
        std::cout << "From: " << tx["from"] << " -> To: " << tx["to"] << " | Amt: " << tx["amount"] << "\n";
}

void ManagerState::handleResponse(const nlohmann::json& res) {
    if (res["status"] == "ok") std::cout << "SUCCESS!\n";
    else std::cout << "ERROR: " << res.value("message", "Unknown error") << "\n";
}

void ManagerState::clearInput() { std::cin.clear(); std::cin.ignore(256, '\n'); }