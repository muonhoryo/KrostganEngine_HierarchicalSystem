
#include <GameObject.h>
#include <iostream>

using namespace sf;

//
//
//ctors
//
//

void GameObject::ctor_Initialize(const Texture& renTexture, float maxSizeInPixels) {

	if (RendShader != nullptr)
		RenderSt.shader = RendShader;

	RenSprite->setTexture(renTexture);
	Vector2u size = renTexture.getSize();
	if (size.x < size.y) {
		MinMaxSizeRatio = (float)size.x / (float)size.y;
		IsVertical = true;
	}
	else {
		MinMaxSizeRatio = (float)size.y / (float)size.x;
		IsVertical = false;
	}
	TextureResizingCoef = maxSizeInPixels / max(size.x, size.y);

}
Sprite& GameObject::ctor_InitOwner() {
	RenSprite = new Sprite();
	return *RenSprite;
}

GameObject::GameObject(
	const Texture& RenTexture,
	Vector2f		GlobalPosition,
	float			GlobalScale,
	float			GlobalRotation,
	Color			SprColor,
	Shader* RendShader)

	:GameObject(
		RenTexture,
		(float)max(RenTexture.getSize().x, RenTexture.getSize().y),
		GlobalPosition,
		GlobalScale,
		GlobalRotation,
		SprColor,
		RendShader)
{}

GameObject::GameObject(
	const Texture& RenTexture,
	float			maxSizeInPixels,
	Vector2f		GlobalPosition,
	float			GlobalScale,
	float			GlobalRotation,
	Color			SprColor,
	Shader* RendShader)
	:WorldTransfObj(ctor_InitOwner(), GlobalPosition, GlobalScale, GlobalRotation ,ctor_GetOrigin(RenTexture)),
	RendShader(RendShader) {

	ctor_Initialize(RenTexture, maxSizeInPixels);

	ITransformableObj::SetGlobalScale(GlobalScale * TextureResizingCoef);
	//SetGlobalPosition(GlobalPosition);
	RenSprite->setColor(SprColor);
}

GameObject::GameObject(
	const Texture& RenTexture,
	WorldTransfObj& Parent,
	Vector2f			LocalPosition,
	float				LocalScale,
	float				LocalRotation,
	Color				SprColor,
	Shader* RendShader)

	:GameObject(
		RenTexture,
		Parent,
		(float)max(RenTexture.getSize().x, RenTexture.getSize().y),
		LocalPosition,
		LocalScale,
		LocalRotation,
		SprColor,
		RendShader)
{}

GameObject::GameObject(
	const Texture& RenTexture,
	WorldTransfObj& Parent,
	float				maxSizeInPixels,
	Vector2f			LocalPosition,
	float				LocalScale,
	float				LocalRotation,
	Color				SprColor,
	Shader* RendShader)
	:WorldTransfObj(ctor_InitOwner(), Parent, LocalPosition, LocalScale, LocalRotation, ctor_GetOrigin(RenTexture)),
	RendShader(RendShader) {

	ctor_Initialize(RenTexture, maxSizeInPixels);

	ITransformableObj::SetLocalScale(LocalScale * TextureResizingCoef);
	RenSprite->setColor(SprColor);
}

GameObject::~GameObject() {
	delete RenSprite;
}

void GameObject::Draw(RenderWindow& window) {

	window.draw(*RenSprite, RenderSt);
}

//
//
//getters
//
//

const Texture& GameObject::GetRenTexture() const {
	return *RenSprite->getTexture();
}
float			GameObject::GetSpriteMinMaxRatio() const {
	return MinMaxSizeRatio;
}
bool			GameObject::IsSpriteVertical() const {
	return IsVertical;
}

float			GameObject::GetMaxSpritePixSize() const {
	return GetSpritePixSize(true);
}
float	GameObject::GetMinSpritePixSize() const {
	return GetSpritePixSize(false);
}
float	GameObject::GetSpritePixSize(bool isMax) const {
	Vector2f scale = RenSprite->getScale();
	if (IsVertical == isMax) {

		return RenSprite->getTexture()->getSize().y * scale.y;
	}
	else {

		return RenSprite->getTexture()->getSize().x * scale.x;
	}
}

Shader* GameObject::GetShader() const {
	return RendShader;
}
