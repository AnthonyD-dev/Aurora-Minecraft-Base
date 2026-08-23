#include "GUI.h"
#include "MinecraftFont.h"
#include "ArialBoldFont.h"
#include "Hooks.cpp"

void GUI::ReInit(HWND& hWnd)
{
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui::StyleColorsAurora();
	ImGui_ImplWin32_Init(hWnd);
	ImGui_ImplOpenGL3_Init();

}

void GUI::Shutdown()
{
	draw = false;
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void GUI::Draw()
{
	ImGuiIO& io = ImGui::GetIO(); (void)io;

		io.WantCaptureMouse = true;
	bool watermark = true;
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowBgAlpha(1);
	ImGui::Begin("##AuroraWatermark", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings);
	if (watermark)
	{
		#pragma region watermarktitle
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
		ImGui::TextColored(ImVec4(0.70f, 0.22f, 0.33f, 1.00f), "A");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.76f, 0.25f, 0.37f, 1.00f), "U");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.82f, 0.28f, 0.41f, 1.00f), "R");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.88f, 0.31f, 0.45f, 1.00f), "O");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.94f, 0.34f, 0.49f, 1.00f), "R");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(1.00f, 0.37f, 0.53f, 1.00f), "A");
		ImGui::PopStyleVar();
		ImGui::SameLine();
		ImGui::Text(" | ");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(1.00f, 0.37f, 0.53f, 1.00f), "Premium");
		#pragma endregion
	}
	ImGui::End();
	if (draw)
	{
		static int tab = 0;
		static bool showMenu = true;
		if (GetAsyncKeyState(VK_INSERT) & 1) // Toggle menu with INSERT
			showMenu = !showMenu;

		ImGui::SetNextWindowSize(ImVec2(700, 420), ImGuiCond_Once);
		ImGui::Begin("##EMPTYTITLE", &showMenu, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings);
		#pragma region title
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
		ImGui::TextColored(ImVec4(0.70f, 0.22f, 0.33f, 1.00f), "A");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.76f, 0.25f, 0.37f, 1.00f), "U");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.82f, 0.28f, 0.41f, 1.00f), "R");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.88f, 0.31f, 0.45f, 1.00f), "O");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(0.94f, 0.34f, 0.49f, 1.00f), "R");
		ImGui::SameLine();
		ImGui::TextColored(ImVec4(1.00f, 0.37f, 0.53f, 1.00f), "A");
		ImGui::PopStyleVar();
		#pragma endregion
		ImGui::Separator();

		ImGui::BeginChild("##AuroraTabs", ImVec2(130, 0), true, ImGuiWindowFlags_NoScrollbar);
		AuroraTab("Combat", 0);
		AuroraTab("Movement", 1);
		AuroraTab("Render", 2);
		AuroraTab("World", 3);
		AuroraTab("Misc", 4);
		AuroraTab("Settings", 5);
		ImGui::EndChild();

		/*ImGui::BeginChild("Sidebar", ImVec2(120, 0), true);
		{
			if (CustomTabButton("Combat", tab == 0)) tab = 0;
			if (CustomTabButton("Movement", tab == 1)) tab = 1;
			if (CustomTabButton("Render", tab == 2)) tab = 2;
			if (CustomTabButton("World", tab == 3)) tab = 3;
			if (CustomTabButton("Misc", tab == 4)) tab = 4;
			if (CustomTabButton("Settings", tab == 5)) tab = 5;
		}
		ImGui::EndChild();*/

		static AuroraModuleCard speed = { "Speed", "Movement speed modifier", false };
		ImGui::SameLine();

		// Right side main content
		ImGui::BeginChild("MainContent", ImVec2(0, 0), true);
		{
			switch (g_Tab) {
			case 0: 
				ImGui::Text("Combat Settings");
				AuroraHeader("Combat");
				AuroraCheckbox("Kill Aura", &KillAura);
				AuroraCheckbox("Auto Clicker", &AutoClicker);
				AuroraCheckbox("Criticals", &Criticals);
				AuroraCheckbox("Aim Assist", &AimAssist);
				AuroraSliderFloat("Reach", &Reach, 1.0f, 6.0f);
				AuroraSliderFloat("Velocity", &Velocity, 0.0f, 100.0f);
				AuroraSliderFloat("Aim Strength", &AimStrength, 0.0f, 1.0f);
				AuroraSliderFloat("Click Speed", &ClickSpeed, 1.0f, 20.0f);
				break;
			case 1: 
				ImGui::Text("Movement Settings");
				AuroraHeader("Movement");
				AuroraModuleBlock(speed);
				break;
			case 2: 
				ImGui::Text("Render Tweaks"); 
				break;
			case 3: 
				ImGui::Text("World Utilities"); 
				break;
			case 4: 
				ImGui::Text("Misc Features"); 
				break;
			case 5: 
				ImGui::Text("Options & UI");
				ImGui::ColorEdit4("Accent Color", (float*)&accentColor);
				break;
			}
		}
		ImGui::EndChild();

		ImGui::End();
	}
	ImGui::EndFrame();
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

//
// Singleton stuff (ignore)
//

GUI* GUI::p_instance;
std::mutex GUI::mutex;

void GUI::Init(HWND& hWnd)
{
	if (p_instance != nullptr)
		return;

	p_instance = new GUI(hWnd);
}

void GUI::Destroy()
{
	if (p_instance == nullptr)
		return;

	p_instance->Shutdown();

	delete p_instance;
	p_instance = nullptr;
}

GUI* GUI::Get()
{
	std::lock_guard<std::mutex> lock(mutex);

	if (p_instance == nullptr)
		return nullptr; // should init but for practical reasons does not

	return p_instance;
}

bool GUI::IsInit()
{
	return p_instance != nullptr;
}