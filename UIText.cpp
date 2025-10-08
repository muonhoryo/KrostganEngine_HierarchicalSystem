
#include <UIText.h>

using namespace sf;

Text& UIText::ctor_InitOwner(const string& textStr, unsigned int characterSize) {

	if (text != nullptr)
		return *text;

	auto fnt = new Font();
	bool res = fnt->loadFromFile("Sources/arial.ttf");
	if (!res)
		throw exception("Cant load font from file");

	text = new Text(textStr, *fnt, characterSize);
	return *text;
}
Vector2f UIText::ctor_GetUISize(const string& textStr, unsigned int characterSize) {
	auto& txt = ctor_InitOwner(textStr, characterSize);
	auto bounds = txt.getGlobalBounds();
	return Vector2f(bounds.width, bounds.height);
}

UIText::UIText(
	UIElement*		Parent,
	const string	textStr,
	unsigned int	characterSize,
	Vector2f		LocalPosition,
	Vector2f		LocalScale,
	Vector2f		Anchor)
	:UIElement(
		ctor_InitOwner(textStr, characterSize),
		Parent,
		LocalPosition,
		LocalScale,
		0,
		Anchor,
		ctor_GetUISize(textStr, characterSize))
{}

UIText::UIText(
	UIElement* Parent,
	const string		textStr,
	unsigned int		characterSize,
	Vector2f			LocalPosition,
	float				LocalScale,
	Vector2f			Anchor)
	:UIText(
		Parent,
		textStr,
		characterSize,
		LocalPosition,
		Vector2f(LocalScale, LocalScale),
		Anchor)
{}

UIText::UIText(
	const string		textStr,
	unsigned int		characterSize,
	Vector2f			GlobalPosition,
	Vector2f			GlobalScale,
	Vector2f			Anchor)
	:UIElement(
		ctor_InitOwner(textStr, characterSize),
		GlobalPosition,
		GlobalScale,
		0,
		Anchor,
		ctor_GetUISize(textStr, characterSize))
{}

UIText::UIText(
	const string		textStr,
	unsigned int		characterSize,
	Vector2f			GlobalPosition,
	float				GlobalScale,
	Vector2f			Anchor)
	:UIText(
		textStr,
		characterSize,
		GlobalPosition,
		Vector2f(GlobalScale, GlobalScale),
		Anchor)
{}

void UIText::Draw(RenderWindow& window) {
	window.draw(*text);
}
void	UIText::SetFont(const Font& font) {
	text->setFont(font);
}