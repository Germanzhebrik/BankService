#pragma once
#include "IUIState.h"
#include <string>
#include <limits>

class UIContext;
class ClientState;
class ManagerState;
class AdminState;
class GuestState;

class LoginState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;

private:
    void clearInput();
};