#pragma once
#include "IUIState.h"
#include <nlohmann/json.hpp>

class UIContext;
class GuestState;

class ManagerState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;

private:
    void approveClients(UIContext& context);
    void manageEnterprises(UIContext& context);
    void approveSalaries(UIContext& context);
    void manageLocks(UIContext& context);
    void viewClientHistory(UIContext& context);
    void handleResponse(const nlohmann::json& res);
    void clearInput();
};