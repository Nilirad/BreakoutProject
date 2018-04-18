#include "EditorScreen.h"
#include "EditorState.h"
#include <BreakoutEngine/src/Const/SizeConstants.h>
#include <BreakoutEngine/src/ImGui/imgui.h>
#include <BreakoutEngine/src/ImGui/imgui-SFML.h>
#include <BreakoutEngine/src/IO/LevelFileManager.h>
#include <BreakoutEngine/src/Input/KeyboardManager.h>
#include <BreakoutEngine/src/Input/MouseManager.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <vector>
#include <fstream>

EditorScreen::EditorScreen(EditorState& state)
	: mState(state)
	, mView(sf::FloatRect(0.f, 0.f, PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT))
	, mBlockInfo()
	, mBlockType(BlockType::Soft)
	, mEditorMode(EditorMode::Blocks)
	, mPowerUp(PowerUp::None)
	, mMousePos(0.f, 0.f)
	, mCell(sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT))
	, mSelectedShape(sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT))
	, mSelectedIdx(-1)
	, mCurrentLevel(1)
	, mNumLevels(0)
	, mTryingQuit(false)
	, mUnsaved(false)
	, mSwitchingLevel(false)
{
	mView.setViewport(sf::FloatRect(0.f, 0.f, 0.667f, 1.f));

	mNumLevels = LevelFileManager::loadNumLevels();
	if (mNumLevels > 0) {
		mBlockInfo = LevelFileManager::loadFromFile(1);
	}
	else {
		createNewLevel();
	}

	mCell.setFillColor(sf::Color::Transparent);
	mCell.setOutlineColor(sf::Color::White);
	mCell.setOutlineThickness(0.2f);
	mSelectedShape.setFillColor(sf::Color::Transparent);
	mSelectedShape.setOutlineColor(sf::Color::Red);
	mSelectedShape.setOutlineThickness(0.2f);
}

void EditorScreen::handleInput(sf::Window& window) {
	if (KeyboardManager::isKeyPressedSingle(sf::Keyboard::Escape)) {
		mEditorMode = EditorMode::Blocks;
		mSelectedIdx = -1;
	}

	if (mEditorMode == EditorMode::Blocks) {
		if (MouseManager::isButtonPressedSingle(sf::Mouse::Left)) {
			if (positionBlock()) {
				selectBlock();
			}
		} else if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
			positionBlock();
		}
	}

	if (mEditorMode == EditorMode::Blocks && sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
		deleteBlock();
	}

	if (mEditorMode == EditorMode::PowerUps && MouseManager::isButtonPressedSingle(sf::Mouse::Left)) {
		setPowerUp();
	}

	if (mEditorMode == EditorMode::PowerUps && sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
		removePowerUp();
	}

	if (mSelectedIdx > -1 && KeyboardManager::isKeyPressedSingle(sf::Keyboard::Delete)) {
		auto it = mBlockInfo.begin() += mSelectedIdx;
		mBlockInfo.erase(it);
		mSelectedIdx = -1;
	}

	sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
	mMousePos = mState.mWindow.mapPixelToCoords(pixelPos, mView);
}

void EditorScreen::update(sf::Time dt) {
	destroyAllEntities(&mEcs);
	for (size_t i = 0; i < mBlockInfo.size(); i++) {
		int id = createBlock(&mEcs, mBlockInfo[i], i);
	}

	// Editor window
	bool open = true;
	ImGuiWindowFlags windowFlags = 0;
	windowFlags |= ImGuiWindowFlags_NoResize;
	windowFlags |= ImGuiWindowFlags_NoMove;
	windowFlags |= ImGuiWindowFlags_NoCollapse;

	ImGui::Begin("Editor", &open, windowFlags);
	ImGui::SetWindowSize(ImVec2(400, 800)); ImGui::SameLine();
	ImGui::SetWindowPos(ImVec2(800, 0));

	static int targetLevel;
	int sliderLevelIndex = mCurrentLevel;
	ImGui::SliderInt("Level", &sliderLevelIndex, 1, mNumLevels);
	if (mCurrentLevel != sliderLevelIndex) {
		mSwitchingLevel = true;
		targetLevel = sliderLevelIndex;
	}
	if (mSwitchingLevel) {
		switchLevel(targetLevel);
	}
	ImGui::Text(mUnsaved ? "UNSAVED" : "");
	if (ImGui::Button("Save")) {
		LevelFileManager::saveToFile(mBlockInfo, mCurrentLevel);
		mUnsaved = false;
	}
	ImGui::SameLine();
	if (ImGui::Button("New level")) {
		LevelFileManager::saveToFile(mBlockInfo, mCurrentLevel);
		createNewLevel();
		mUnsaved = false;
	}
	ImGui::SameLine();
	if (ImGui::Button("Delete level")) {
		ImGui::OpenPopup("Delete level?");
	}
	if (ImGui::BeginPopupModal("Delete level?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::Text("Do you really want to delete this level?\n\n");
		if (ImGui::Button("Ok", ImVec2(120, 0))) {
			deleteLevel();
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(120, 0))) {
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}

	ImGui::Separator();

	char blocks[32];
	sprintf_s(blocks, 32, "Blocks: %d", mBlockInfo.size());
	ImGui::Text(blocks);

	char position[32];
	sprintf_s(position, 32, "Mouse pos: %.2f, %.2f", mMousePos.x, mMousePos.y);
	ImGui::Text(position);


	int cellX = (int)(mMousePos.x / BLOCK_WIDTH);
	int cellY = (int)(mMousePos.y / BLOCK_HEIGHT);
	float cellPosX = BLOCK_WIDTH * cellX;
	float cellPosY = BLOCK_HEIGHT * cellY;
	mCell.setPosition(cellPosX, cellPosY);
	char cell[32];
	sprintf_s(cell, 32, "Cell: %d, %d", cellX, cellY);
	ImGui::Text(cell);

	char selected[32];
	sprintf_s(selected, 32, "Selected: %d", mSelectedIdx);
	ImGui::Text(selected);

	if (mSelectedIdx > -1) {
		float posX = BLOCK_WIDTH * mBlockInfo[mSelectedIdx].x;
		float posY = BLOCK_HEIGHT * mBlockInfo[mSelectedIdx].y;
		mSelectedShape.setPosition(posX, posY);
	}

	if (ImGui::RadioButton("Soft", (int*)(&mBlockType), (int)BlockType::Soft)) {
		mEditorMode = EditorMode::Blocks;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Medium", (int*)(&mBlockType), (int)BlockType::Medium)) {
		mEditorMode = EditorMode::Blocks;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Hard", (int*)(&mBlockType), (int)BlockType::Hard)) {
		mEditorMode = EditorMode::Blocks;
	}

	if (ImGui::RadioButton("None", (int*)(&mPowerUp), (int)PowerUp::None)) {
		mEditorMode = EditorMode::PowerUps;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Fireball", (int*)(&mPowerUp), (int)PowerUp::Fireball)) {
		mEditorMode = EditorMode::PowerUps;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Large paddle", (int*)(&mPowerUp), (int)PowerUp::LargePaddle)) {
		mEditorMode = EditorMode::PowerUps;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Sticky ball", (int*)(&mPowerUp), (int)PowerUp::StickyBall)) {
		mEditorMode = EditorMode::PowerUps;
	}

	if (ImGui::RadioButton("Life", (int*)(&mPowerUp), (int)PowerUp::Life)) {
		mEditorMode = EditorMode::PowerUps;
	}
	ImGui::SameLine();

	if (ImGui::RadioButton("Projectiles", (int*)(&mPowerUp), (int)PowerUp::Projectiles)) {
		mEditorMode = EditorMode::PowerUps;
	}

	if (mSelectedIdx > -1) {
		ImGui::Separator();
		if (ImGui::Combo("Type", (int*)(&mBlockInfo[mSelectedIdx].type), "Soft\0Medium\0Hard\0\0")) {
			mUnsaved = true;
		}
		if (ImGui::Combo("Power-up", (int*)(&mBlockInfo[mSelectedIdx].powerUp), "None\0Fireball\0Large paddle\0Sticky ball\0Life\0Projectiles\0\0")) {
			mUnsaved = true;
		}
		if (ImGui::Combo("Trigger", (int*)(&mBlockInfo[mSelectedIdx].trigger), "None\0Bomb\0Balls\0\0")) {
			mUnsaved = true;
		}
	}

	if (mTryingQuit) {
		if (mUnsaved) {
			showQuitModal();
		} else {
			mState.mWindow.close();
		}
	}

	ImGui::End();
}

void EditorScreen::draw(sf::RenderWindow& window) {
	mState.mWindow.setView(mView);
	sf::RectangleShape rect(sf::Vector2f(PLAYFIELD_WIDTH, PLAYFIELD_HEIGHT));
	rect.setFillColor(sf::Color(64, 64, 64));
	mState.mWindow.draw(rect);

	drawFunction(&mEcs, window);

	if (mSelectedIdx > -1) {
		mState.mWindow.draw(mSelectedShape);
	}

	if (mEditorMode == EditorMode::Blocks && mMousePos.x >= 0 && mMousePos.y >= 0
		&& mMousePos.x < PLAYFIELD_WIDTH && mMousePos.y < PLAYFIELD_HEIGHT)
	{
		mState.mWindow.draw(mCell);
	}
}

void EditorScreen::processEvent(sf::Event& event) {
	if (event.type == sf::Event::Closed) {
		mTryingQuit = true;
	}
}

bool EditorScreen::positionBlock() {
	// return if out of bounds
	if (mMousePos.x < 0 || mMousePos.y < 0 || mMousePos.x > PLAYFIELD_WIDTH
		|| mMousePos.y > PLAYFIELD_HEIGHT)
	{
		return false;
	}

	BlockInfo bi;
	bi.x = (int)(mMousePos.x / BLOCK_WIDTH);
	bi.y = (int)(mMousePos.y / BLOCK_HEIGHT);
	bi.type = mBlockType;

	// return if block already exist in that position.
	for each (BlockInfo binfo in mBlockInfo) {
		if (binfo.x == bi.x && binfo.y == bi.y) {
			return true;
		}
	}

	mBlockInfo.push_back(bi);
	mUnsaved = true;
	return false;
}

void EditorScreen::selectBlock() {
	// return if out of bounds
	if (mMousePos.x < 0 || mMousePos.y < 0 || mMousePos.x > PLAYFIELD_WIDTH
		|| mMousePos.y > PLAYFIELD_HEIGHT)
	{
		return;
	}

	int cellX = (int)(mMousePos.x / BLOCK_WIDTH);
	int cellY = (int)(mMousePos.y / BLOCK_HEIGHT);
	for (size_t i = 0; i < mBlockInfo.size(); i++) {
		if (cellX == mBlockInfo[i].x && cellY == mBlockInfo[i].y) {
			mSelectedIdx = i;
			return;
		}
	}
}

void EditorScreen::setPowerUp() {
	if (mMousePos.x < 0 || mMousePos.y < 0 || mMousePos.x > PLAYFIELD_WIDTH
		|| mMousePos.y > PLAYFIELD_HEIGHT)
	{
		return;
	}

	int cellX = (int)(mMousePos.x / BLOCK_WIDTH);
	int cellY = (int)(mMousePos.y / BLOCK_HEIGHT);
	for (size_t i = 0; i < mBlockInfo.size(); i++) {
		if (cellX == mBlockInfo[i].x && cellY == mBlockInfo[i].y) {
			mBlockInfo[i].powerUp = mPowerUp;
			mSelectedIdx = i;
			mUnsaved = true;
			return;
		}
	}
}

void EditorScreen::deleteBlock() {
	if (mMousePos.x < 0 || mMousePos.y < 0 || mMousePos.x > PLAYFIELD_WIDTH
		|| mMousePos.y > PLAYFIELD_HEIGHT)
	{
		return;
	}

	int cellX = (int)(mMousePos.x / BLOCK_WIDTH);
	int cellY = (int)(mMousePos.y / BLOCK_HEIGHT);

	for (auto it = mBlockInfo.begin(); it != mBlockInfo.end(); it++) {
		if (it->x == cellX && it->y == cellY) {
			mBlockInfo.erase(it);
			mSelectedIdx = -1;
			mUnsaved = true;
			return;
		}
	}
}

void EditorScreen::removePowerUp() {
	if (mMousePos.x < 0 || mMousePos.y < 0 || mMousePos.x > PLAYFIELD_WIDTH
		|| mMousePos.y > PLAYFIELD_HEIGHT)
	{
		return;
	}

	int cellX = (int)(mMousePos.x / BLOCK_WIDTH);
	int cellY = (int)(mMousePos.y / BLOCK_HEIGHT);

	for (auto it = mBlockInfo.begin(); it != mBlockInfo.end(); it++) {
		if (it->x == cellX && it->y == cellY) {
			it->powerUp = PowerUp::None;
			mUnsaved = true;
			return;
		}
	}
}

void EditorScreen::createNewLevel() {
	mNumLevels += 1;
	mCurrentLevel = mNumLevels;
	mBlockInfo = std::vector<BlockInfo>();
	LevelFileManager::saveNumLevels(mNumLevels);
	LevelFileManager::saveToFile(mBlockInfo, mCurrentLevel);
	mSelectedIdx = -1;
}

void EditorScreen::deleteLevel() {
	char fileToRemove[32];
	sprintf_s(fileToRemove, 32, "res/Level%d.bin", mCurrentLevel);
	remove(fileToRemove);

	mNumLevels -= 1;
	if (mNumLevels < 1) {
		createNewLevel();
	}

	if (mCurrentLevel > mNumLevels) {
		mCurrentLevel = mNumLevels;
	}
	for (int i = mCurrentLevel; i <= mNumLevels; i++) {
		char oldName[32];
		sprintf_s(oldName, 32, "res/Level%d.bin", i + 1);
		char newName[32];
		sprintf_s(newName, 32, "res/Level%d.bin", i);
		rename(oldName, newName);
	}
	LevelFileManager::saveNumLevels(mNumLevels);
	mBlockInfo = LevelFileManager::loadFromFile(mCurrentLevel);
	mSelectedIdx = -1;
	mUnsaved = false;
}

void EditorScreen::showQuitModal() {
	ImGui::OpenPopup("Save before quit?");
	if (ImGui::BeginPopupModal("Save before quit?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::Text("Do you want to save work before quit?\n\n");
		if (ImGui::Button("Yes", ImVec2(120, 0))) {
			LevelFileManager::saveToFile(mBlockInfo, mCurrentLevel);
			mState.mWindow.close();
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("No", ImVec2(120, 0))) {
			mState.mWindow.close();
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(120, 0))) {
			mTryingQuit = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}

void EditorScreen::showSaveModal(int& newLevel) {
	ImGui::OpenPopup("Save?");
	if (ImGui::BeginPopupModal("Save?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::Text("Do you want to save level before switching?\n\n");
		if (ImGui::Button("Yes", ImVec2(120, 0))) {
			LevelFileManager::saveToFile(mBlockInfo, mCurrentLevel);
			mUnsaved = false;
			mBlockInfo = LevelFileManager::loadFromFile(newLevel);
			mCurrentLevel = newLevel;
			mSelectedIdx = -1;
			mSwitchingLevel = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("No", ImVec2(120, 0))) {
			mBlockInfo = LevelFileManager::loadFromFile(newLevel);
			mCurrentLevel = newLevel;
			mSelectedIdx = -1;
			mSwitchingLevel = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(120, 0))) {
			newLevel = mCurrentLevel;
			mSwitchingLevel = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}

void EditorScreen::switchLevel(int& newLevel) {
	if (mUnsaved) {
		showSaveModal(newLevel);
	} else {
		mBlockInfo = LevelFileManager::loadFromFile(newLevel);
		mCurrentLevel = newLevel;
		mSelectedIdx = -1;
		mSwitchingLevel = false;
	}
}
