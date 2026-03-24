#pragma once
#include "IUIState.h"
#include <nlohmann/json.hpp>

class UIContext;
class GuestState;

class AdminState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;

private:
    void showLogs(UIContext& context);
    void showTransactions(UIContext& context);
    void rollback(UIContext& context);
    void unblock(UIContext& context);
    void deleteUser(UIContext& context);
    void handleResponse(const nlohmann::json& res);
    void clearInput();
};