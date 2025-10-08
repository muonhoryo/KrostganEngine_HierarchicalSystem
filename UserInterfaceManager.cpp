
#include <UserInterfaceManager.h>

void UserInterfaceManager::Initialize(RenderWindow& window) {
	Instance = new UserInterfaceManager();
	Instance->Window = &window;
	Vector2f size = (Vector2f)Instance->Window->getSize();
	Vector2f pos = Vector2f(0, 0);
	UserInterface = new UIEmpty(pos, DEFAULT_SCALE, DEFAULT_ANCHOR, size);
}