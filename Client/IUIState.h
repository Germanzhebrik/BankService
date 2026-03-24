#pragma once
#include <iostream>
#include <string>
#include <nlohmann/json.hpp>

class UIContext;

class IUIState {
protected:
	void pause() {
		std::cout << "\nPress Enter to continue...";
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cin.get();
	}
public:
	virtual ~IUIState() = default;
	virtual void render() = 0;
	virtual void handleInput(UIContext& context) = 0;
};