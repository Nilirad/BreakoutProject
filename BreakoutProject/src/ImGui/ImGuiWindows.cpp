#include "ImGuiWindows.h"
#include "../String/Localization.h"
#include <BreakoutEngine/src/ImGui/imgui.h>
#include <SFML/Graphics/RenderWindow.hpp>


void ImGuiWindows::showQuitDialog(sf::RenderWindow& window, bool* paused, bool* tryingQuit) {
	ImGui::Begin("Quit Modal", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoScrollbar);
	ImGui::OpenPopup(Localization::getString(StringID::QuitGameModal));
	if (ImGui::BeginPopupModal(Localization::getString(StringID::QuitGameModal), NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		if (ImGui::Button(Localization::getString(StringID::Ok), ImVec2(120, 0))) {
			window.close();
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button(Localization::getString(StringID::Cancel), ImVec2(120, 0))) {
			if (tryingQuit != nullptr) *tryingQuit = false;
			if (paused != nullptr) *paused = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
	ImGui::End();
}
