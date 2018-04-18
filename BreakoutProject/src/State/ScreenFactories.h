#pragma once

#include "MainMenuState/MainMenuScreen.h"
#include "PlayingState/PlayingScreen.h"
#include "PlayingState/PauseScreen.h"
#include "PlayingState/GameOverScreen.h"
#include "PlayingState/EndingScreen.h"

class MainMenuState;
class PlayingState;

// MainMenuState

static Screen* createMainMenuScreen(State& state) {
	return new MainMenuScreen((MainMenuState&)state);
}


// PlayingState

static Screen* createPlayingScreen(State& state) {
	return new PlayingScreen((PlayingState&)state);
}

static Screen* createPauseScreen(State& state) {
	return new PauseScreen((PlayingState&)state);
}

static Screen* createGameOverScreen(State& state) {
	return new GameOverScreen((PlayingState&)state);
}

static Screen* createEndingScreen(State& state) {
	return new EndingScreen((PlayingState&)state);
}
