
#include <UIImage.h>
#include <iostream>

using namespace sf;

//
//
//ctors
//
//

void UIImage::ctor_Initialize(const Texture& renTexture) {

	if (RendShader != nullptr)
		RenderSt.shader = RendShader;

	RenSprite->setTexture(renTexture);
}
Sprite& UIImage::ctor_InitOwner() {
	RenSprite = new Sprite();
	return *RenSprite;
}

UIImage::UIImage(
	const Texture& RenTexture,
	Vector2f		GlobalPosition,
	Vector2f		GlobalScale,
	float			GlobalRotation,
	Vector2f		Anchor,
	Color			SprColor,
	Shader* RendShader,
	char			RendLayer)
	:UIElement(
		ctor_InitOwner(),
		GlobalPosition,
		GlobalScale,
		GlobalRotation,
		Anchor,
		(Vector2f)RenTexture.getSize()),
	RendShader(RendShader)
{
	ctor_Initialize(RenTexture);

	//SetGlobalScale(GlobalScale );
	//SetGlobalPosition(GlobalPosition);
}

UIImage::UIImage(
	const Texture& RenTexture,
	Vector2f		GlobalPosition,
	float			GlobalScale,
	float			GlobalRotation,
	Vector2f		Anchor,
	Color			SprColor,
	Shader* RendShader,
	char			RendLayer)
	:UIImage(
		RenTexture,
		GlobalPosition,
		Vector2f(GlobalScale, GlobalScale),
		GlobalRotation,
		Anchor,
		SprColor,
		RendShader,
		RendLayer)
{}

UIImage::UIImage(
	const Texture& RenTexture,
	UIElement* Parent,
	Vector2f			LocalPosition,
	Vector2f			LocalScale,
	float				LocalRotation,
	Vector2f			Anchor,
	Color				SprColor,
	Shader* RendShader,
	char				RendLayer)
	:UIElement(
		ctor_InitOwner(),
		Parent,
		LocalPosition,
		LocalScale,
		LocalRotation,
		Anchor,
		(Vector2f)RenTexture.getSize()),
	RendShader(RendShader)
{
	ctor_Initialize(RenTexture);

	//SetLocalScale(LocalScale );
	//SetGlobalPosition(GlobalPosition);
}

UIImage::UIImage(
	const Texture& RenTexture,
	UIElement* Parent,
	Vector2f		LocalPosition,
	float			LocalScale,
	float			LocalRotation,
	Vector2f		Anchor,
	Color			SprColor,
	Shader* RendShader,
	char			RendLayer)
	:UIImage(
		RenTexture,
		Parent,
		LocalPosition,
		Vector2f(LocalScale, LocalScale),
		LocalRotation,
		Anchor,
		SprColor,
		RendShader,
		RendLayer)
{}

UIImage::~UIImage() {
	delete RenSprite;
}

void UIImage::Draw(RenderWindow& window) {

	window.draw(*RenSprite, RenderSt);
}

//
//
//getters
//
//

const Texture& UIImage::GetRenTexture() const {
	return *RenSprite->getTexture();
}

Shader* UIImage::GetShader() const {
	return RendShader;
}