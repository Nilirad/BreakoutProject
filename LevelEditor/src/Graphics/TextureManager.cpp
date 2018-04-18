#include "TextureManager.h"

std::map<TextureID, char*> TextureManager::mFilenames;
std::map<TextureID, sf::Texture> TextureManager::mTextures;

void TextureManager::init() {
	mFilenames[TextureID::None] = "res/img/empty.png";
	mFilenames[TextureID::Fireball] = "res/img/fireball.png";
	mFilenames[TextureID::LargePaddle] = "res/img/large-paddle.png";
	mFilenames[TextureID::StickyBall] = "res/img/sticky-ball.png";
	mFilenames[TextureID::Life] = "res/img/life.png";

	for (unsigned int i = 0; i < (unsigned int)TextureID::Count; i++) {
		if (!mTextures[(TextureID)i].loadFromFile(mFilenames[(TextureID)i])) {
			printf("ERROR: Cannot open file \"%s\"", mFilenames[(TextureID)i]);
		}
	}
}

sf::Texture* TextureManager::getTexture(TextureID id) {
	return &mTextures[id];
}
