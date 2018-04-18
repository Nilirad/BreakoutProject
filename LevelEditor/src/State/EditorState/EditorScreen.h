#pragma once

#include <BreakoutEngine/src/Screen.h>
#include "../../ECS/Component.h"
#include <BreakoutEngine/src/State.h>
#include <BreakoutEngine/src/Common/BlockInfo.h>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <vector>

class EditorState;

enum class EditorMode { Blocks, PowerUps };

class EditorScreen : public Screen {
public:
	EditorScreen(EditorState& state);

	virtual void handleInput(sf::Window& window) override;
	virtual void update(sf::Time dt) override;
	virtual void draw(sf::RenderWindow& window) override;
	virtual void processEvent(sf::Event& event) override;

private:
	bool positionBlock();
	void selectBlock();
	void setPowerUp();
	void deleteBlock();
	void removePowerUp();
	void createNewLevel();
	void deleteLevel();
	void showQuitModal();
	void showSaveModal(int& newLevel);
	void switchLevel(int& newLevel);

	EditorState& mState;
	World mEcs;
	sf::View mView;
	std::vector<BlockInfo> mBlockInfo;
	BlockType mBlockType;
	EditorMode mEditorMode;
	PowerUp mPowerUp;
	sf::Vector2f mMousePos;
	sf::RectangleShape mCell;
	sf::RectangleShape mSelectedShape;
	int mSelectedIdx;
	int mCurrentLevel;
	int mNumLevels;
	bool mTryingQuit;
	bool mUnsaved;
	bool mSwitchingLevel;
};