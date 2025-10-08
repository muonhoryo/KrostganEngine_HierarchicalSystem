#pragma once

#include <SFML/Graphics.hpp>
#include <WorldTransfObj.h>
#include <IDrawable.h>

using namespace sf;
class GameObject final :public WorldTransfObj,public IDrawable {
public:
	GameObject(
		const Texture& RenTexture,
		Vector2f		GlobalPosition = Vector2f(0, 0),
		float			GlobalScale = DEFAULT_SCALE_SNG,
		float			GlobalRotation = 0,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr);

	GameObject(
		const Texture& RenTexture,
		float			maxSizeInPixels,
		Vector2f		GlobalPosition = Vector2f(0, 0),
		float			GlobalScale = DEFAULT_SCALE_SNG,
		float			GlobalRotation = 0,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr);

	GameObject(
		const Texture& RenTexture,
		WorldTransfObj& Parent,
		Vector2f			LocalPosition = Vector2f(0, 0),
		float				LocalScale = DEFAULT_SCALE_SNG,
		float				LocalRotation = 0,
		Color				SprColor = Color::White,
		Shader* RendShader = nullptr);

	GameObject(
		const Texture& RenTexture,
		WorldTransfObj& Parent,
		float				maxSizeInPixels,
		Vector2f			LocalPosition = Vector2f(0, 0),
		float				LocalScale = DEFAULT_SCALE_SNG,
		float				LocalRotation = 0,
		Color				SprColor = Color::White,
		Shader* RendShader = nullptr);

	virtual ~GameObject();

	const Texture& GetRenTexture() const;
	float			GetSpriteMinMaxRatio() const;
	/// <summary>
	/// Return greatest size of sprite in pixels on render screen
	/// </summary>
	/// <returns></returns>
	float			GetMaxSpritePixSize() const;
	/// <summary>
	/// Return least size of sprite in pixels on render screen
	/// </summary>
	/// <returns></returns>
	float			GetMinSpritePixSize() const;
	bool			IsSpriteVertical() const;
	Shader* GetShader() const;

	void	Draw(RenderWindow& window) override;

protected:
	void		ctor_Initialize(const Texture& renTexture, float maxSizeInPixels);
	Sprite& ctor_InitOwner();
	Vector2f	ctor_GetOrigin(const Texture& tex) const {
		Vector2u texSize = tex.getSize();
		return Vector2f((float)texSize.x / 2, (float)texSize.y / 2);
	}


private:
	Sprite*			RenSprite;
	float			MinMaxSizeRatio = 1;
	bool			IsVertical;
	float			TextureResizingCoef = 1;
	RenderStates	RenderSt;
	Shader*			RendShader;

	float GetSpritePixSize(bool isMax) const;
};