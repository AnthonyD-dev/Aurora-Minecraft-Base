#ifndef GUI_H_
#define GUI_H_

#include <memory>
#include <thread>
#include <chrono>
#include <mutex>

#include <Windows.h>
#include <ImGui/imgui.h>
#include <ImGui/backends/imgui_impl_win32.h>
#include <ImGui/backends/imgui_impl_opengl3.h>
#include <ImGui/imgui_internal.h>
#include <unordered_map>

class GUI final
{
public:
	GUI(const GUI&) = delete;
	void operator=(const GUI&) = delete;

	static void Init(HWND& hWnd);
	static void Destroy();
	static GUI* Get();
	static bool IsInit();

	void Draw();
	void ReInit(HWND& hWnd);
	void Shutdown();
    bool KillAura = false;

    bool AutoClicker = false;
    float ClickSpeed = 10.0f;

    float Reach = 3.0f;
    bool Criticals = false;

    float Velocity = 100.0f;

    bool AimAssist = false;
    float AimStrength = 0.5f;

    int g_AuroraTab = 0;

    bool AuroraTab2(const char* label, int tab_id, ImVec2 size = ImVec2(120, 35))
    {
        ImGui::PushID(label);

        bool selected = (g_AuroraTab == tab_id);

        ImVec4 col_idle = ImVec4(0.13f, 0.09f, 0.11f, 1.00f);
        ImVec4 col_hover = ImVec4(0.18f, 0.12f, 0.13f, 1.00f);
        ImVec4 col_active = ImVec4(0.70f, 0.22f, 0.33f, 1.00f);
        ImVec4 col_text = selected ? ImVec4(0.96f, 0.92f, 0.93f, 1.00f)
            : ImVec4(0.70f, 0.65f, 0.67f, 1.00f);

        if (selected)
            ImGui::PushStyleColor(ImGuiCol_Button, col_active);
        else
            ImGui::PushStyleColor(ImGuiCol_Button, col_idle);

        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col_hover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, col_active);
        ImGui::PushStyleColor(ImGuiCol_Text, col_text);

        if (ImGui::Button(label, size))
            g_AuroraTab = tab_id;

        ImGui::PopStyleColor(4);
        ImGui::PopID();

        return selected;
    }

    bool AuroraButton(const char* label, ImVec2 size = ImVec2(0, 32))
    {
        ImGui::PushID(label);

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.13f, 0.09f, 0.11f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.70f, 0.22f, 0.33f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.88f, 0.31f, 0.45f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.92f, 0.93f, 1.00f));

        bool pressed = ImGui::Button(label, size);

        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar();

        ImGui::PopID();
        return pressed;
    }

    bool AuroraCheckbox(const char* label, bool* v)
    {
        ImGui::PushID(label);

        ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.88f, 0.31f, 0.45f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.13f, 0.09f, 0.11f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.18f, 0.12f, 0.13f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.70f, 0.22f, 0.33f, 1.00f));

        bool changed = ImGui::Checkbox(label, v);

        ImGui::PopStyleColor(4);
        ImGui::PopID();

        return changed;
    }

    bool AuroraSliderFloat(const char* label, float* v, float v_min, float v_max)
    {
        ImGui::PushID(label);

        ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.70f, 0.22f, 0.33f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.88f, 0.31f, 0.45f, 1.00f));

        bool changed = ImGui::SliderFloat(label, v, v_min, v_max, "%.2f");

        ImGui::PopStyleColor(2);
        ImGui::PopID();

        return changed;
    }

    void AuroraHeader(const char* text)
    {
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.88f, 0.31f, 0.45f, 1.00f), text);
        ImGui::Separator();
        ImGui::Spacing();
    }
    struct AuroraModuleCard
    {
        const char* name;
        const char* desc;
        bool enabled;
    };

    bool AuroraModuleBlock(AuroraModuleCard& m)
    {
        ImGui::BeginChild(m.name, ImVec2(420, 80), true, ImGuiWindowFlags_NoScrollbar);

        ImDrawList* draw = ImGui::GetWindowDrawList();

        ImVec2 win_pos = ImGui::GetWindowPos();
        ImVec2 win_size = ImGui::GetWindowSize();

        draw->AddRectFilled(
            win_pos,
            ImVec2(win_pos.x + 4, win_pos.y + win_size.y),
            IM_COL32(179, 56, 84, 255)
        );

        ImGui::SetCursorPos(ImVec2(30, 20));

        ImGui::TextColored(ImVec4(0.96f, 0.92f, 0.93f, 1.0f), "%s", m.name);
        ImGui::TextDisabled("%s", m.desc);

        float btnW = 60.0f;

        ImGui::SameLine(ImGui::GetWindowWidth() - btnW - 5);

        ImGui::PushStyleColor(ImGuiCol_Button,
            m.enabled ? ImVec4(0.70f, 0.22f, 0.33f, 1.0f)
            : ImVec4(0.13f, 0.09f, 0.11f, 1.0f));

        if (ImGui::Button(m.enabled ? "ON" : "OFF", ImVec2(btnW, 25)))
            m.enabled = !m.enabled;

        ImGui::PopStyleColor();

        ImGui::EndChild();
        return m.enabled;
    }

    int g_Tab = 0;

    bool AuroraTab(const char* label, int id)
    {
        bool active = (g_Tab == id);

        ImGui::PushStyleColor(ImGuiCol_Button,
            active ? ImVec4(0.70f, 0.22f, 0.33f, 1.0f)
            : ImVec4(0.13f, 0.09f, 0.11f, 1.0f));

        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
            ImVec4(0.18f, 0.12f, 0.13f, 1.0f));

        if (ImGui::Button(label, ImVec2(120, 35)))
            g_Tab = id;

        ImGui::PopStyleColor(2);

        return active;
    }


    bool AuroraSidebarTab(const char* label, int id)
    {
        bool selected = (g_AuroraTab == id);

        ImGui::PushID(label);

        ImVec2 size = ImVec2(120, 38);

        ImVec4 col = selected ?
            ImVec4(0.70f, 0.22f, 0.33f, 1.0f) :
            ImVec4(0.13f, 0.09f, 0.11f, 1.0f);

        ImVec4 hover = ImVec4(0.18f, 0.12f, 0.13f, 1.0f);

        if (selected)
            ImGui::PushStyleColor(ImGuiCol_Button, col);
        else
            ImGui::PushStyleColor(ImGuiCol_Button, col);

        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, hover);

        if (ImGui::Button(label, size))
            g_AuroraTab = id;

        ImGui::PopStyleColor(3);
        ImGui::PopID();

        return selected;
    }
    bool CustomTabButton(const char* label, bool selected, ImVec2 size = ImVec2(100, 30), float rounding = 6.0f)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *ImGui::GetCurrentContext();
        const ImGuiStyle& style = g.Style;

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 text_size = ImGui::CalcTextSize(label);
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, 0)) return false;

        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImU32 col = selected
            ? ImGui::GetColorU32(ImVec4(accentColor))
            : ImGui::GetColorU32(ImVec4(0.15f, 0.15f, 0.15f, 1.0f));

        if (ImGui::IsItemHovered())
            col = ImGui::GetColorU32(ImVec4(0.3f, 0.3f, 0.3f, 1.0f));

        draw->AddRectFilled(bb.Min, bb.Max, col, rounding);

        ImVec2 text_pos = ImVec2(
            pos.x + (size.x - text_size.x) * 0.5f,
            pos.y + (size.y - text_size.y) * 0.5f
        );

        draw->AddText(text_pos, ImGui::GetColorU32(ImVec4(1, 1, 1, 1)), label);

        return ImGui::IsItemClicked();
    }
    bool AnimatedTabButton(const char* label, int tabID, int& selectedTab, ImVec2 size = ImVec2(120, 35))
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGui::PushID(label);

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 text_size = ImGui::CalcTextSize(label);
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, ImGui::GetID(label))) {
            ImGui::PopID();
            return false;
        }

        static std::unordered_map<std::string, float> hoverAnim;
        float& t = hoverAnim[label]; // transition value: 0 = idle, 1 = fully hovered
        bool hovered = ImGui::IsMouseHoveringRect(bb.Min, bb.Max);
        t = ImClamp(t + (hovered ? 0.1f : -0.1f), 0.0f, 1.0f);

        bool active = (selectedTab == tabID);
        float alpha = active ? 1.0f : ImLerp(0.2f, 0.4f, t);

        ImU32 bgColor = ImGui::GetColorU32(ImVec4(0.2f, 0.5f, 1.0f, alpha));
        ImU32 textColor = ImGui::GetColorU32(ImVec4(1, 1, 1, 1));

        ImDrawList* draw = ImGui::GetWindowDrawList();
        draw->AddRectFilled(bb.Min, bb.Max, bgColor, 8.0f);

        ImVec2 text_pos = ImVec2(
            bb.Min.x + (size.x - text_size.x) * 0.5f,
            bb.Min.y + (size.y - text_size.y) * 0.5f
        );

        draw->AddText(text_pos, textColor, label);

        bool clicked = ImGui::IsMouseClicked(ImGuiMouseButton_Left) && hovered;
        if (clicked)
            selectedTab = tabID;

        ImGui::PopID();
        return clicked;
    }
    bool CustomCheckbox(const char* label, bool* v)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGui::PushID(label);

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 size(22, 22);
        ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, ImGui::GetID(label))) {
            ImGui::PopID();
            return false;
        }

        // Colors
        ImU32 col_bg = ImGui::GetColorU32(*v ? ImVec4(accentColor) : ImVec4(0.15f, 0.15f, 0.15f, 1.0f));
        ImU32 col_border = ImGui::GetColorU32(ImVec4(0, 0, 0, 1));
        ImU32 col_check = ImGui::GetColorU32(ImVec4(1, 1, 1, 1));

        ImDrawList* draw = ImGui::GetWindowDrawList();
        draw->AddRectFilled(bb.Min, bb.Max, col_bg, 6.0f);
        draw->AddRect(bb.Min, bb.Max, col_border, 6.0f);

        if (*v)
            draw->AddText(ImVec2(pos.x + 5, pos.y + 2), col_check, "✔");

        if (ImGui::IsItemClicked())
            *v = !*v;

        ImGui::SameLine();
        ImGui::Text("%s", label);

        ImGui::PopID();
        return true;
    }
    bool CustomSliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f")
    {
        ImGui::PushID(label);

        ImVec2 barSize = ImVec2(200, 6);
        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImGui::InvisibleButton("##slider", ImVec2(barSize.x, 20));
        bool active = ImGui::IsItemActive();
        bool hovered = ImGui::IsItemHovered();

        if (active)
        {
            float mouse_x = ImGui::GetIO().MousePos.x;
            float new_value = (mouse_x - pos.x) / barSize.x;
            new_value = ImClamp(new_value, 0.0f, 1.0f);
            *v = v_min + (v_max - v_min) * new_value;
        }

        float t = (*v - v_min) / (v_max - v_min);
        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImU32 bg = ImGui::GetColorU32(ImVec4(accentColor));
        ImU32 fill = ImGui::GetColorU32(ImVec4(0.3f, 0.7f, 1.0f, 1));

        draw->AddRectFilled(pos, ImVec2(pos.x + barSize.x, pos.y + barSize.y), bg, 3.0f);
        draw->AddRectFilled(pos, ImVec2(pos.x + barSize.x * t, pos.y + barSize.y), fill, 3.0f);

        ImGui::SameLine();
        ImGui::SetCursorPosY(pos.y - 2);
        ImGui::Text("%s: ", label);
        ImGui::SameLine();
        ImGui::Text(format, *v);

        ImGui::PopID();
        return true;
    }

private:
	GUI(HWND& hWnd)
	{
		ReInit(hWnd);
	}

public:
	bool draw = true;
    ImVec4 accentColor = ImVec4(0.88f, 0.31f, 0.45f, 1.00f);

private:
	static GUI* p_instance;
	static std::mutex mutex;
};

#endif