#include "imgui.h"
#include "imgui_internal.h"
#include <unordered_map>
#include <map>

namespace Custom {
	bool Button(const char* label, const ImVec2& size_arg = ImVec2(0, 0), ImGuiButtonFlags flags = 0);
	bool InsertCheat(const char* label, ImTextureID icon);

	bool InsertInformation(const char* label, const char* value);

	bool Checkbox(const char* label, bool* v);
};
