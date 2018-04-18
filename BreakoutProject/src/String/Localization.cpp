#include "Localization.h"
#include <fstream>

std::string Localization::mStrings[(int)StringID::Count * (int)Language::Count];
Language Localization::mCurrentLanguage;
const char* Localization::LANGUAGE_FILENAME = "res/language.bin";

void Localization::init() {
	loadFromFile();

	setString(StringID::Title, Language::English, u8"BRICK BREAKING GAME");
	setString(StringID::Play, Language::English, u8"Play");
	setString(StringID::QuitGameModal, Language::English, u8"Quit game?");
	setString(StringID::QuitGameModalText, Language::English, u8"Do you really want to quit?\n\n");
	setString(StringID::Ok, Language::English, u8"Ok");
	setString(StringID::Cancel, Language::English, u8"Cancel");
	setString(StringID::Options, Language::English, u8"Options");
	setString(StringID::Language, Language::English, u8"Language");
	setString(StringID::QuitApp, Language::English, u8"Quit");
	setString(StringID::Back, Language::English, u8"Back");
	setString(StringID::Score, Language::English, u8"Score: ");
	setString(StringID::Lives, Language::English, u8"Lives: ");
	setString(StringID::Pause, Language::English, u8"PAUSE");
	setString(StringID::Continue, Language::English, u8"Continue");
	setString(StringID::QuitPlaying, Language::English, u8"Quit");
	setString(StringID::QuitPlayingModal, Language::English, u8"Quit playing?");
	setString(StringID::QuitPlayingModalText, Language::English, u8"Do you really want to quit playing?\n\n");
	setString(StringID::GameOver, Language::English, u8"Game Over");
	setString(StringID::YourScore, Language::English, u8"Your score is ");
	setString(StringID::Congratulations, Language::English, u8"CONGRATULATIONS!");
	setString(StringID::FinishedGame, Language::English, u8"You finished the game!");

	setString(StringID::Title, Language::Italian, u8"BRICK BREAKING GAME");
	setString(StringID::Play, Language::Italian, u8"Gioca");
	setString(StringID::QuitGameModal, Language::Italian, u8"Uscire dal gioco?");
	setString(StringID::QuitGameModalText, Language::Italian, u8"Vuoi veramente uscire dal gioco?\n\n");
	setString(StringID::Ok, Language::Italian, u8"Ok");
	setString(StringID::Cancel, Language::Italian, u8"Annulla");
	setString(StringID::Options, Language::Italian, u8"Opzioni");
	setString(StringID::Language, Language::Italian, u8"Lingua");
	setString(StringID::QuitApp, Language::Italian, u8"Esci");
	setString(StringID::Back, Language::Italian, u8"Indietro");
	setString(StringID::Score, Language::Italian, u8"Punti: ");
	setString(StringID::Lives, Language::Italian, u8"Vite: ");
	setString(StringID::Pause, Language::Italian, u8"PAUSA");
	setString(StringID::Continue, Language::Italian, u8"Continua");
	setString(StringID::QuitPlaying, Language::Italian, u8"Esci");
	setString(StringID::QuitPlayingModal, Language::Italian, u8"Uscire dalla partita?");
	setString(StringID::QuitPlayingModalText, Language::Italian, u8"Vuoi smettere questa partita?\n\n");
	setString(StringID::GameOver, Language::Italian, u8"Game Over");
	setString(StringID::YourScore, Language::Italian, u8"Il tuo punteggio è di ");
	setString(StringID::Congratulations, Language::Italian, u8"CONGRATULAZIONI!");
	setString(StringID::FinishedGame, Language::Italian, u8"Hai finito il gioco!");
}

const char* Localization::getString(StringID stringID) {
	return mStrings[(int)mCurrentLanguage * (int)StringID::Count + (int)stringID].c_str();
}

sf::String Localization::getSfmlString(StringID stringID) {
	std::string str = mStrings[(int)mCurrentLanguage * (int)StringID::Count + (int)stringID];
	return sf::String::fromUtf8(str.begin(), str.end());
}

void Localization::setLanguage(Language language) {
	mCurrentLanguage = language;
}

Language* Localization::getLanguagePtr() {
	return &mCurrentLanguage;
}

void Localization::saveToFile() {
	using namespace std;
	ofstream file(LANGUAGE_FILENAME, ios::out | ios::binary | ios::trunc);
	if (file.is_open()) {
		file.write((const char*)(&mCurrentLanguage), sizeof(Language));
	}
}

void Localization::loadFromFile() {
	using namespace std;
	streampos size;
	ifstream file(LANGUAGE_FILENAME, ios::in | ios::binary | ios::ate);

	if (file.is_open()) {
		size = file.tellg();
		file.seekg(0, ios::beg);
		file.read(reinterpret_cast<char*>(&mCurrentLanguage), sizeof(Language));
		file.close();
	}
	else {
		mCurrentLanguage = Language::English;
	}
}

void Localization::setString(StringID stringID, Language language, char* str) {
	mStrings[(int)language * (int)StringID::Count + (int)stringID] = str;
}
