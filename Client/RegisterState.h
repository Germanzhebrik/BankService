#pragma once
#include "IUIState.h"
#include <string>
#include <limits>

class UIContext;
class GuestState;

class RegisterState : public IUIState {
public:
    void render() override;
    void handleInput(UIContext& context) override;

private:
    void clearInput();
};