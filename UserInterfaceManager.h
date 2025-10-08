#pragma once

#include <UIEmpty.h>
#include <IDrawable.h>
#include <vector>

using namespace std;

class UserInterfaceManager final {

private:
	UserInterfaceManager() {}

	static inline UIEmpty* UserInterface = nullptr;
	static inline UserInterfaceManager* Instance;
	RenderWindow* Window = nullptr;

public:
	static void Initialize(RenderWindow& window);
	static UIEmpty& GetRoot() {
		return *UserInterface;
	}
};