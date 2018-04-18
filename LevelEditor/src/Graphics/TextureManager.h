#pragma once

#include <SFML/Graphics/Texture.hpp>
#include <map>

enum class TextureID : unsigned int {
	None,
	Fireball,
	LargePaddle,
	StickyBall,
	Life,

	Count ///< Keep last
};

class TextureManager {
public:
	static void init();
	
	static sf::Texture* getTexture(TextureID id);

private:
	static std::map<TextureID, char*> mFilenames;
	static std::map<TextureID, sf::Texture> mTextures;
};