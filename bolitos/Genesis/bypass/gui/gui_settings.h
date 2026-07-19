#include "imgui/imgui.h"

namespace c {

	inline ImVec4 border = ImColor(93, 60, 210, 100);

	namespace background {

		inline ImVec4 bg = ImColor(15, 15, 15, 175);
		inline float rounding = 10.f;
	}

	namespace button {
		inline ImVec4 background = ImColor(93, 60, 210, 175);
		inline ImVec4 background_hover = ImColor(93, 60, 210);
		inline float rounding = 8.f;
	}
}