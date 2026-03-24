#pragma once
#include "IUIState.h"

class UIContext;
class LoginState;
class RegisterState;

class GuestState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;
};