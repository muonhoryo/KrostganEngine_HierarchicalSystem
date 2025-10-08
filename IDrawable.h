#pragma once

#include <SFML/Graphics.hpp>

using namespace sf;

class IDrawable {

public:
	virtual void Draw(RenderWindow& window) = 0;

	bool IsActive = true;
};