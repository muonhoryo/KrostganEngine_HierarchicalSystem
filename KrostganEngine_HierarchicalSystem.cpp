// KrostganEngine_HierarchicalSystem.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <IDrawable.h>
#include <array>
#include <GameObject.h>
#include <UserInterfaceManager.h>
#include <UIText.h>

using namespace sf;
using namespace std;

struct CONST {
	static inline const float MoveSpeed = 5;
	static inline const float GrowingSpeed = 0.025;
	static inline const float RotationSpeed = 2;
};

int main()
{
	RenderWindow wind;
	wind.create(VideoMode(700, 700), "Press R to restart",Style::Default);

	Texture guardTex;
	Texture bruisTex;
	guardTex.loadFromFile("Sources/KV_FV_Guardian_3.png");
	bruisTex.loadFromFile("Sources/KV_FV_Bruiser.png");
	string hint =
		"WASD - move object\n"
		"ZX - scale object\n"
		"QE - rotate object\n"
		"F - change transformable object";
	string name_guard = "guard";
	string name_bruis = "bruiser";

	UserInterfaceManager::Initialize(wind);

	array<GameObject*, 2> objs{
		new GameObject(guardTex,Vector2f(350,350),0.1, 0,Color::Green),
		new GameObject(bruisTex,Vector2f(450,400),0.05)
	};
	array<UIElement*, 2> uiEls{
		new UIText(nullptr, hint, 30u,DEFAULT_POSITION,DEFAULT_SCALE,Vector2f(1,1)),
		new UIText(nullptr,name_guard,48u,DEFAULT_POSITION,DEFAULT_SCALE,Vector2f(0,1))
	};
	Vector2f uiOrig_txt = uiEls[0]->GetGlobalUISize();
	uiOrig_txt.x += 10;
	uiOrig_txt.y += 10;
	uiEls[0]->SetOrigin(uiOrig_txt);

	uiOrig_txt = Vector2f(0, uiEls[1]->GetGlobalUISize().y);
	uiOrig_txt.x += 50;
	uiOrig_txt.y += 110;
	uiEls[1]->SetOrigin(uiOrig_txt);
	uiEls[1]->SetGlobalRotation(45);

	objs[1]->SetParent(objs[0]);
	objs[1]->SetOrigin(Vector2f(-1, -1));

	Event inputEvent;
	GameObject* selectedObj = objs[0];
	bool isSelectedParent = true;
	Vector2f scale;
	Vector2f newOrigin;

	while (true) {

		while (wind.pollEvent(inputEvent)) {

			if (inputEvent.type == Event::KeyPressed) {
				switch (inputEvent.key.code)
				{
				case Keyboard::A:
					selectedObj->Move_Local(Vector2f(-CONST::MoveSpeed, 0));
					break;
				case Keyboard::D:
					selectedObj->Move_Local(Vector2f(CONST::MoveSpeed, 0));
					break;
				case Keyboard::W:
					selectedObj->Move_Local(Vector2f(0, -CONST::MoveSpeed));
					break;
				case Keyboard::S:
					selectedObj->Move_Local(Vector2f(0, CONST::MoveSpeed));
					break;
				case Keyboard::Z:
					scale = selectedObj->GetLocalScale();
					scale.x += CONST::GrowingSpeed;
					selectedObj->SetLocalScale(scale);
					break;
				case Keyboard::X:
					scale = selectedObj->GetLocalScale();
					scale.x -= CONST::GrowingSpeed;
					selectedObj->SetLocalScale(scale);
					break;
				case Keyboard::F:
					selectedObj = isSelectedParent ? objs[1] : objs[0];
					dynamic_cast<UIText*>(uiEls[1])->text->setString(isSelectedParent ? name_bruis : name_guard);
					isSelectedParent = !isSelectedParent;
					break;
				case Keyboard::Q:
					selectedObj->Rotate_Local(-CONST::RotationSpeed);
					break;
				case Keyboard::E:
					selectedObj->Rotate_Local(CONST::RotationSpeed);
					break;
				default:
					break;
				}
			}
			else if (inputEvent.type == Event::Resized) {

				Vector2f size = (Vector2f)wind.getSize();
				FloatRect visibleArea(0, 0, size.x, size.y);
				wind.setView(sf::View(visibleArea));
				UserInterfaceManager::GetRoot().SetGlobalUISize(size);
			}
			else if (inputEvent.type == Event::Closed) {
				wind.close();
				exit(0);
			}
		}

		//Draw graphics
		wind.clear();
		for (auto dr : objs) {
			dr->Draw(wind);
		}
		for (auto dr : uiEls) {
			dr->Draw(wind);
		}
		wind.display();
	}
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
