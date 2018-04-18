#pragma once

#include <SFML/System/String.hpp>
#include <string>

enum class StringID {
	Title,
	Play,
	QuitGameModal,
	QuitGameModalText,
	Ok,
	Cancel,
	Options,
	Language,
	QuitApp,
	Back,
	Score,
	Lives,
	Pause,
	Continue,
	QuitPlaying,
	QuitPlayingModal,
	QuitPlayingModalText,
	GameOver,
	YourScore,
	Congratulations,
	FinishedGame,

	Count
};

enum class Language {
	English,
	Italian,
	
	Count
};

class Localization {
public:
	static void init();
	static const char* getString(StringID stringID);
	static sf::String getSfmlString(StringID stringID);
	static void setLanguage(Language language);
	static Language* getLanguagePtr();
	static void saveToFile();
	static void loadFromFile();

private:
	static const char* LANGUAGE_FILENAME;

	static void setString(StringID stringID, Language language, char* str);

	static std::string mStrings[(int)StringID::Count * (int)Language::Count];
	static Language mCurrentLanguage;
};