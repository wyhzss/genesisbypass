#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui_custom.h"
#include "../gui_settings.h"
#include <iostream>
#include <unordered_map>
#include <map>

using namespace ImGui;

struct button_state {
	ImVec4 background;
};

bool Custom::Button(const char* label, const ImVec2& size_arg, ImGuiButtonFlags flags) {
	ImGuiWindow* window = GetCurrentWindow();
	if (window->SkipItems)
		return false;

	ImGuiContext& g = *GImGui;
	const ImGuiStyle& style = g.Style;
	const ImGuiID id = window->GetID(label);
	const ImVec2 label_size = CalcTextSize(label, NULL, true);
	ImGuiIO& io = ImGui::GetIO();

	ImVec2 pos = window->DC.CursorPos;
	ImVec2 size = CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

	const ImRect bb(pos, pos + size);
	ItemSize(size, style.FramePadding.y);
	if (!ItemAdd(bb, id))
		return false;

	bool hovered, held;
	bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

	static std::map<ImGuiID, button_state> anim;
	auto it_anim = anim.find(id);

	if (it_anim == anim.end())
	{
		anim.insert({ id, button_state() });
		it_anim = anim.find(id);
	}

	// Render
	it_anim->second.background = ImLerp(it_anim->second.background, IsItemActive() || hovered ? ColorConvertU32ToFloat4(ImColor(c::button::background_hover)) : ColorConvertU32ToFloat4(ImColor(c::button::background)), 0.2f);

	RenderNavHighlight(bb, id);
	RenderFrame(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(it_anim->second.background), true, c::button::rounding);

	RenderTextClipped(bb.Min + style.FramePadding, bb.Max - style.FramePadding, label, NULL, &label_size, style.ButtonTextAlign, &bb);

	return pressed;
}


struct subscription_state {
	ImVec4 background;
};

bool Custom::InsertCheat(const char* label, ImTextureID icon) {
	ImGuiWindow* window = GetCurrentWindow();
	if (window->SkipItems)
		return false;

	ImGuiContext& g = *GImGui;
	const ImGuiStyle& style = g.Style;
	const ImGuiID id = window->GetID(label);
	const ImVec2 label_size = CalcTextSize(label, NULL, true);
	ImGuiIO& io = ImGui::GetIO();

	ImVec2 pos = window->DC.CursorPos;
	ImVec2 size = CalcItemSize(ImVec2(ImGui::GetWindowWidth() - 100, 50), label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

	const ImRect bb(pos, pos + size);
	ItemSize(size, style.FramePadding.y);
	if (!ItemAdd(bb, id))
		return false;

	bool hovered, held;
	bool pressed = ButtonBehavior(bb, id, &hovered, &held, 0);

	static std::map<ImGuiID, subscription_state> anim;
	auto it_anim = anim.find(id);

	if (it_anim == anim.end())
	{
		anim.insert({ id, subscription_state() });
		it_anim = anim.find(id);
	}

	it_anim->second.background = ImLerp(it_anim->second.background, IsItemActive() || hovered ? ImColor(87, 83, 78, 75) : ImColor(87, 83, 78, 45), g.IO.DeltaTime * 6.f);

	RenderNavHighlight(bb, id);
	RenderFrame(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(it_anim->second.background), true, c::button::rounding);

	ImGui::GetWindowDrawList()->AddImageRounded(icon, bb.Min + ImVec2(20, 8), ImVec2(192 / 5.5, 192 / 5.5) + bb.Min + ImVec2(20, 8), ImVec2(0, 0), ImVec2(1, 1), ImColor(255, 255, 255), 20.f);

	RenderTextClipped(bb.Min + style.FramePadding, bb.Max - style.FramePadding, "Select", NULL, &label_size, style.ButtonTextAlign, &bb);
	return pressed;
}

struct information_state {
	ImVec4 background;
};

bool Custom::InsertInformation(const char* label, const char* value) {
	ImGuiWindow* window = GetCurrentWindow();
	if (window->SkipItems)
		return false;

	ImGuiContext& g = *GImGui;
	const ImGuiStyle& style = g.Style;
	const ImGuiID id = window->GetID(label);
	const ImVec2 label_size = CalcTextSize(label, NULL, true);
	ImGuiIO& io = ImGui::GetIO();

	ImVec2 pos = window->DC.CursorPos;
	ImVec2 size = CalcItemSize(ImVec2(ImGui::GetWindowWidth() - 100, 50), label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

	const ImRect bb(pos, pos + size);
	ItemSize(size, style.FramePadding.y);
	if (!ItemAdd(bb, id))
		return false;

	bool hovered, held;
	bool pressed = ButtonBehavior(bb, id, &hovered, &held, 0);

	static std::map<ImGuiID, information_state> anim;
	auto it_anim = anim.find(id);

	if (it_anim == anim.end())
	{
		anim.insert({ id, information_state() });
		it_anim = anim.find(id);
	}

	it_anim->second.background = ImLerp(it_anim->second.background, IsItemActive() || hovered ? ImColor(87, 83, 78, 75) : ImColor(87, 83, 78, 45), g.IO.DeltaTime * 6.f);

	RenderNavHighlight(bb, id);
	RenderFrame(bb.Min, bb.Max, ImGui::ColorConvertFloat4ToU32(it_anim->second.background), true, c::button::rounding);

	ImGui::GetWindowDrawList()->AddText(io.Fonts->Fonts[2], 18.0f, ImVec2(bb.Min.x + 20, bb.Min.y + (bb.GetHeight() / 2) - (ImGui::CalcTextSize(label).y / 2)), ImColor(255, 255, 255), label);
	ImGui::GetWindowDrawList()->AddText(io.Fonts->Fonts[2], 18.0f, ImVec2(bb.GetWidth() - ImGui::CalcTextSize(value).x, bb.Min.y + (bb.GetHeight() / 2) - (ImGui::CalcTextSize(label).y / 2)), ImColor(255, 255, 255), value);

	return pressed;
}


bool Custom::Checkbox(const char* label, bool* v) {

	ImGuiWindow* window = GetCurrentWindow();
	ImDrawList* draw = window->DrawList;

	ImGuiContext& g = *GImGui;
	ImGuiStyle& style = g.Style;
	ImGuiID id = window->GetID(label);
	ImVec2 label_size = CalcTextSize(label, NULL, true);

	float w = GetWindowWidth() - 40;
	ImVec2 size = { 40, 20 };

	ImVec2 pos = window->DC.CursorPos;
	ImRect frame_bb(pos + ImVec2(w - size.x, 0), pos + ImVec2(w, size.y));
	ImRect total_bb(pos, pos + ImVec2(w, label_size.y));
	ItemAdd(total_bb, id);
	ItemSize(total_bb, style.FramePadding.y);

	bool hovered, held;
	bool pressed = ButtonBehavior(frame_bb, id, &hovered, &held);
	if (pressed) {

		*v = !(*v);
		MarkItemEdited(id);
	}

	static std::unordered_map < ImGuiID, float > values;
	auto value = values.find(id);
	if (value == values.end()) {

		values.insert({ id, 0.f });
		value = values.find(id);
	}

	value->second = ImLerp(value->second, (*v ? 1.6f : 0.f), 0.08f);

	draw->AddText(ImVec2(total_bb.Min.x, frame_bb.GetCenter().y - label_size.y / 2), *v ? ImColor(GetColorU32(ImGuiCol_Text)) : ImColor(GetColorU32(ImGuiCol_TextDisabled)), label);

	draw->AddRectFilled(frame_bb.Min, frame_bb.Max, ImColor(87, 83, 78, 45), 10);

	draw->AddCircleFilled(ImVec2(frame_bb.Min.x + 8 + (14 * value->second), frame_bb.GetCenter().y), 7, *v ? ImColor(c::border) : ImColor(GetColorU32(ImGuiCol_TextDisabled)), 30);

	return pressed;
}