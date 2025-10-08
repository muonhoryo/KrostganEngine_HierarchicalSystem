#pragma once

#include <UIElement.h>
#include <IDrawable.h>


class UIImage : public UIElement , public IDrawable{
public:
	UIImage(
		const Texture& RenTexture,
		Vector2f		GlobalPosition = DEFAULT_POSITION,
		Vector2f		GlobalScale = DEFAULT_SCALE,
		float			GlobalRotation=0,
		Vector2f		Anchor = DEFAULT_ANCHOR,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr,
		char			RendLayer = 0);

	UIImage(
		const Texture& RenTexture,
		Vector2f		GlobalPosition = DEFAULT_POSITION,
		float			GlobalScale = 1,
		float			GlobalRotation = 0,
		Vector2f		Anchor = DEFAULT_ANCHOR,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr,
		char			RendLayer = 0);

	UIImage(
		const Texture& RenTexture,
		UIElement* Parent,
		Vector2f		LocalPosition = DEFAULT_POSITION,
		Vector2f		LocalScale = DEFAULT_SCALE,
		float			LocalRotation = 0,
		Vector2f		Anchor = DEFAULT_ANCHOR,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr,
		char			RendLayer = 0);

	UIImage(
		const Texture& RenTexture,
		UIElement* Parent,
		Vector2f		LocalPosition = DEFAULT_POSITION,
		float			LocalScale = 1,
		float			LocalRotation = 0,
		Vector2f		Anchor = DEFAULT_ANCHOR,
		Color			SprColor = Color::White,
		Shader* RendShader = nullptr,
		char			RendLayer = 0);

	virtual ~UIImage();

public:
	const Texture& GetRenTexture() const;
	Shader* GetShader() const;

protected:
	void	Draw(RenderWindow& window)  override;

	void		ctor_Initialize(const Texture& renTexture);
	Sprite& ctor_InitOwner();
	/*Vector2f	ctor_GetOrigin(const Texture& tex) const {
		Vector2u texSize = tex.getSize();
		return Vector2f((float)texSize.x / 2, (float)texSize.y / 2);
	}*/

private:
	Sprite* RenSprite;
	RenderStates	RenderSt;
	Shader* RendShader;
};