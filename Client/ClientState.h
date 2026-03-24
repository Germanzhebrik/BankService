#pragma once
#include "IUIState.h"
#include <iomanip>
#include <limits>
#include <nlohmann/json.hpp>

class UIContext;
class GuestState;

class ClientState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;

private:
    void executeTransfer(UIContext& context);
    void handleResponse(const nlohmann::json& res);
    void showAllBanks(UIContext& context);
    void manageAccounts(UIContext& context);
    void manageDeposits(UIContext& context);
    void manageEnterprises(UIContext& context);
    void printMyAccounts(UIContext& context);
    void printMyDeposits(UIContext& context);
    void showHistory(UIContext& context);
    void clearInput();
};