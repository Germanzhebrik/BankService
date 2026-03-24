#include "NetworkClient.h"
#include "UIContext.h"
#include "GuestState.h"

int main()
{
	try {
		NetworkClient user("127.0.0.1", 5000);
		user.connectToServer();

		UIContext ui(user);
		ui.setState(std::make_unique<GuestState>());

		ui.run();
	}
	catch (const std::exception& e) {
		std::cerr << "\n[FATAL ERROR]: " << e.what() << std::endl;
		system("pause");
		return 1;
	}
	return 0;
}
