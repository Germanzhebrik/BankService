#pragma once
#include <memory>
#include <string>
#include <utility>
#include "NetworkClient.h"
#include "IUIState.h"

class UIContext {
private:
	std::unique_ptr<IUIState> currentState_;
	NetworkClient& client_;
	bool isRunning_ = true;

	std::string userId_;
	std::string userRole_;
public:
	UIContext(NetworkClient& client)
		: client_(client) {}

	void setState(std::unique_ptr<IUIState> newState) {
		currentState_ = std::move(newState);
	}

	NetworkClient& getClient() const noexcept { return client_; }
	void setSession(std::string id, std::string role) { 
		userId_ = std::move(id); 
		userRole_ = std::move(role); 
	}
	const std::string& getUserId() const noexcept { return userId_; }
	const std::string& getUserRole() const noexcept { return userRole_; }

	void stop() { isRunning_ = false; }
	void run() {
		while (isRunning_ && currentState_) {
			currentState_->render();
			currentState_->handleInput(*this);
		}
	}
};