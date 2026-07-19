#include "gui.h"
#include "gui_settings.h"

#include <thread>

#include "../img/genesis.h"
#include "../img/gosth.h"
#include "../img/skript.h"

#include "particle/AnimVector.h"

void gui::render_blur(HWND hwnd)
{
	struct ACCENTPOLICY
	{
		int na;
		int nf;
		int nc;
		int nA;
	};
	struct WINCOMPATTRDATA
	{
		int na;
		PVOID pd;
		ULONG ul;
	};

	const HINSTANCE hm = LoadLibrary("user32.dll");
	if (hm)
	{
		typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WINCOMPATTRDATA*);

		const pSetWindowCompositionAttribute SetWindowCompositionAttribute = (pSetWindowCompositionAttribute)GetProcAddress(hm, "SetWindowCompositionAttribute");
		if (SetWindowCompositionAttribute)
		{
			ACCENTPOLICY policy = { 3, 0, 0, 0 }; // and even works 4,0,155,0 (Acrylic blur)
			WINCOMPATTRDATA data = { 19, &policy,sizeof(ACCENTPOLICY) };
			SetWindowCompositionAttribute(hwnd, &data);
		}
		FreeLibrary(hm);
	}
}

void gui::initialize()
{
	WNDCLASSEX WndClass = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, "genesis", NULL };
	RegisterClassEx(&WndClass);

	hWnd = CreateWindowEx(NULL, WndClass.lpszClassName, "genesis", WS_POPUP, (GetSystemMetrics(SM_CXSCREEN) / 2) - (size.x / 2), (GetSystemMetrics(SM_CYSCREEN) / 2) - (size.y / 2), size.x, size.y, NULL, NULL, WndClass.hInstance, NULL);

	render_blur(hWnd);
	MARGINS Margins = { -1 };
	DwmExtendFrameIntoClientArea(hWnd, &Margins);

	if (!CreateDeviceD3D(hWnd))
	{
		CleanupDeviceD3D();
		UnregisterClass(WndClass.lpszClassName, WndClass.hInstance);
		return;
	}

	ShowWindow(hWnd, SW_SHOWDEFAULT);
	UpdateWindow(hWnd);

	{
		ImGui::CreateContext();
		init_style();
	}
	ImGui_ImplWin32_Init(hWnd);
	ImGui_ImplDX11_Init(g_D3dDevice, g_D3dDeviceContext);

	bool Exit = false;
	while (!Exit)
	{
		MSG Msg;
		while (PeekMessageW(&Msg, NULL, 0U, 0U, PM_REMOVE))
		{
			TranslateMessage(&Msg);
			DispatchMessageW(&Msg);

			if (Msg.message == WM_QUIT)
				Exit = true;
		}

		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame(); {
			gui::overlay();
		}
		ImGui::Render();

		float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		g_D3dDeviceContext->OMSetRenderTargets(1, &g_D3dRenderTargetView, NULL);
		g_D3dDeviceContext->ClearRenderTargetView(g_D3dRenderTargetView, clearColor);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
		g_D3dSwapChain->Present(1, 0);
	}

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	CleanupDeviceD3D();
	DestroyWindow(hWnd);
	UnregisterClass(WndClass.lpszClassName, WndClass.hInstance);
}

void gui::init_style() {
	ImGui::StyleColorsDark();

	ImFontConfig cfg;
	ImGuiIO& io = ImGui::GetIO();

	cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_ForceAutoHint | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor;

	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Verdana.ttf", 16, &cfg, io.Fonts->GetGlyphRangesCyrillic());
	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Verdana.ttf", 25, &cfg, io.Fonts->GetGlyphRangesCyrillic());
	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Verdana.ttf", 18, &cfg, io.Fonts->GetGlyphRangesCyrillic());

	ImGuiStyle* style = &ImGui::GetStyle();

	style->WindowBorderSize = 1.f;
	style->WindowRounding = c::background::rounding;
	style->Colors[ImGuiCol_WindowBg] = c::background::bg;
	style->Colors[ImGuiCol_Border] = c::border;

	if (pic_logo == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_D3dDevice, logo, sizeof(logo), &info, pump, &pic_logo, 0);
	if (pic_skript == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_D3dDevice, skript, sizeof(skript), &info, pump, &pic_skript, 0);
	if (pic_gosth == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_D3dDevice, gosth, sizeof(gosth), &info, pump, &pic_gosth, 0);
}

void gui::mouse_move() {

	ImGui::SetCursorPos(ImVec2(0, 0));
	if (ImGui::InvisibleButton("Move_detector", ImVec2(size.x, size.y)));
	if (ImGui::IsItemActive()) {

		GetWindowRect(hWnd, &rc);
		MoveWindow(hWnd, rc.left + ImGui::GetMouseDragDelta().x, rc.top + ImGui::GetMouseDragDelta().y, size.x, size.y, TRUE);
	}

}

void gui::overlay() {
	if (m_bypass) {
		bypass();
	}

	if (m_login) {
		login();
	}

	if (m_inject) {
		inject();
	}

	if (m_destruct) {
		destruct();
	}
}

bool streammode;

void gui::login() {
	ImGui::SetNextWindowSize(ImVec2(size));
	ImGui::SetNextWindowPos(ImVec2(0, 0));

	ImGui::Begin("login", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);
	{
		static bool loading = false;
		dot_draw();

		Custom::Checkbox("", &streammode);
		ImGui::SetCursorPos({ ImGui::GetWindowWidth() - 20, 10 });
		ImGui::Text("X");
		if (ImGui::IsItemClicked()) {
			exit(0);
		}

		if (!loading) {
			ImGui::GetWindowDrawList()->AddImage(pic_logo, ImVec2(190, 78), ImVec2(146 / 1.3, 158 / 1.3) + ImVec2(189, 78), ImVec2(0, 0), ImVec2(1, 1));

			ImGui::SetCursorPos(ImVec2(130, 225));
			ImGui::BeginGroup();
			{
				ImGui::InputTextEx("##Username", "Username", username, IM_ARRAYSIZE(username), ImVec2(250, 35), NULL);
				ImGui::InputTextEx("##Password", "Password", password, IM_ARRAYSIZE(password), ImVec2(250, 35), NULL);

				if (Custom::Button("Continue", ImVec2(250, 35))) {
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_login = false;
							m_bypass = true;
						});
					taskThread.detach();
				}
				ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 35);
				ImGui::Text("You don't have a account?");
				if (ImGui::IsItemClicked()) {
					// insert your code
				}
			}
			ImGui::EndGroup();
		}

		if (loading) {
			ImGui::SetCursorPos(ImVec2((size.x / 2) - 50, (size.y / 2) - 50));
			ImSpinner::SpinnerLemniscate("SpinnerLemniscate", 50.f, 4.f, c::border, 3.5f);
		}


		mouse_move();
	}
	ImGui::End();
}

void gui::bypass() {
	ImGui::SetNextWindowSize(ImVec2(size));
	ImGui::SetNextWindowPos(ImVec2(0, 0));

	static bool loading;

	ImGui::Begin("bypass", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollWithMouse);
	{
		ImGuiIO& io = ImGui::GetIO();
		auto draw = ImGui::GetWindowDrawList();
		dot_draw();

		Custom::Checkbox("", &streammode);
		ImGui::SetCursorPos({ ImGui::GetWindowWidth() - 20, 10 });
		ImGui::Text("X");
		if (ImGui::IsItemClicked()) {
			exit(0);
		}

		if (!loading) {
			draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, 50), ImColor(255, 255, 255), "Cheats");

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, 80));
			ImGui::BeginGroup();
			{
				if (Custom::InsertCheat("Skript", pic_skript)) {
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_bypass = false;
							m_inject = true;
							selected = "skript";
						});
					taskThread.detach();
				}
				if (Custom::InsertCheat("Gosth", pic_gosth)) {
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_bypass = false;
							m_inject = true;
							selected = "gosth";
						});
					taskThread.detach();
				}
			}
			ImGui::EndGroup();

			draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, ImGui::GetCursorPosY() + 30), ImColor(255, 255, 255), "Information");

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, ImGui::GetCursorPos().y + 65));
			ImGui::BeginGroup();
			{
				Custom::InsertInformation("Expires:", "Lifetime");
				Custom::InsertInformation("Version:", "1.0.0");
				Custom::InsertInformation("Last Update:", "Oct 17 2023");
			}
			ImGui::EndGroup();


		}

		if (loading) {
			ImGui::SetCursorPos(ImVec2((size.x / 2) - 50, (size.y / 2) - 50));
			ImSpinner::SpinnerLemniscate("SpinnerLemniscate", 50.f, 4.f, c::border, 3.5f);
		}



		mouse_move();
	}
	ImGui::End();
}

void gui::inject() {
	ImGui::SetNextWindowSize(ImVec2(size));
	ImGui::SetNextWindowPos(ImVec2(0, 0));

	static bool loading;


	ImGui::Begin("inject", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollWithMouse);
	{
		ImGuiIO& io = ImGui::GetIO();
		auto draw = ImGui::GetWindowDrawList();
		dot_draw();

		Custom::Checkbox("", &streammode);
		ImGui::SetCursorPos({ ImGui::GetWindowWidth() - 20, 10 });
		ImGui::Text("X");
		if (ImGui::IsItemClicked()) {
			exit(0);
		}

		if (!loading) {

			/////draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, 50), ImColor(255, 255, 255), "Injection");

			ImGui::SetCursorPos(ImVec2((ImGui::GetWindowWidth() - 250) / 1.7f, 80));
			ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + 250);
			{
				ImGui::TextWrapped("To perform the log cleanup, press the destruct button to initiate the removal at all logs generated.");
			}
			ImGui::PopTextWrapPos();

			draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, ImGui::GetCursorPosY() + 30), ImColor(255, 255, 255), "Information");

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, ImGui::GetCursorPos().y + 65));
			ImGui::BeginGroup();
			{
				Custom::InsertInformation("Expires:", "Lifetime");
				Custom::InsertInformation("Version:", "1.0.0");
				Custom::InsertInformation("Last Update:", "Oct 17 2023");
			}
			ImGui::EndGroup();

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, ImGui::GetCursorPos().y + 15));
			if (Custom::Button("Inject", ImVec2(ImGui::GetWindowWidth() - 100, 45))) {
				if (selected == "gosth") {
					// inject gosth
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_inject = false;
							m_destruct = true;
						});
					taskThread.detach();
				}

				if (selected == "skript") {
					// inject skript
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_inject = false;
							m_destruct = true;
						});
					taskThread.detach();
				}
			}

		}

		if (loading) {
			ImGui::SetCursorPos(ImVec2((size.x / 2) - 50, (size.y / 2) - 50));
			ImSpinner::SpinnerLemniscate("SpinnerLemniscate", 50.f, 4.f, c::border, 3.5f);
		}

		mouse_move();
	}
	ImGui::End();
}

void gui::destruct() {
	ImGui::SetNextWindowSize(ImVec2(size));
	ImGui::SetNextWindowPos(ImVec2(0, 0));

	static bool loading;

	ImGui::Begin("destruct", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollWithMouse);
	{
		ImGuiIO& io = ImGui::GetIO();
		auto draw = ImGui::GetWindowDrawList();
		dot_draw();

		Custom::Checkbox("", &streammode);
		ImGui::SetCursorPos({ ImGui::GetWindowWidth() - 20, 10 });
		ImGui::Text("X");
		if (ImGui::IsItemClicked()) {
			exit(0);
		}

		if (!loading) {

			//draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, 50), ImColor(255, 255, 255), "Destruction");

			ImGui::SetCursorPos(ImVec2((ImGui::GetWindowWidth() - 250) / 1.7f, 80));
			ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + 250);
			{
				ImGui::TextWrapped("To perform the log cleanup, press the destruct button to initiate the removal at all logs generated.");
			}
			ImGui::PopTextWrapPos();

			draw->AddText(io.Fonts->Fonts[1], 25.0f, ImVec2(55, ImGui::GetCursorPosY() + 30), ImColor(255, 255, 255), "Information");

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, ImGui::GetCursorPos().y + 65));
			ImGui::BeginGroup();
			{
				Custom::InsertInformation("Expires:", "Lifetime");
				Custom::InsertInformation("Version:", "1.0.0");
				Custom::InsertInformation("Last Update:", "Oct 17 2023");
			}
			ImGui::EndGroup();

			ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPos().x + 45, ImGui::GetCursorPos().y + 15));
			if (Custom::Button("Destruct", ImVec2(ImGui::GetWindowWidth() - 100, 45))) {
				if (selected == "gosth") {
					// destruct gosth
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_destruct = false;
							m_bypass = true;
						});
					taskThread.detach();
				}

				if (selected == "skript") {
					// destruct skript
					std::thread taskThread([this]()
						{
							loading = true;

							Sleep(3000);

							loading = false;
							m_destruct = false;
							m_bypass = true;
						});
					taskThread.detach();
				}
			}

		}

		if (loading) {
			ImGui::SetCursorPos(ImVec2((size.x / 2) - 50, (size.y / 2) - 50));
			ImSpinner::SpinnerLemniscate("SpinnerLemniscate", 50.f, 4.f, c::border, 3.5f);
		}

		mouse_move();
	}
	ImGui::End();
}

extern IMGUI_IMPL_API long long ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT __stdcall gui::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return true;

	switch (msg)
	{
	case WM_SIZE:
		return 0;
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU)
			return 0;
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}

void gui::CreateRenderTarget()
{
	ID3D11Texture2D* pBackBuffer;
	g_D3dSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
	g_D3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_D3dRenderTargetView);
	pBackBuffer->Release();
}

bool gui::CreateDeviceD3D(HWND hWnd)
{
	DXGI_SWAP_CHAIN_DESC SwapChainDesc;
	ZeroMemory(&SwapChainDesc, sizeof(SwapChainDesc));
	SwapChainDesc.BufferCount = 2;
	SwapChainDesc.BufferDesc.Width = 0;
	SwapChainDesc.BufferDesc.Height = 0;
	SwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	SwapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	SwapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	SwapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	SwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	SwapChainDesc.OutputWindow = hWnd;
	SwapChainDesc.SampleDesc.Count = 1;
	SwapChainDesc.SampleDesc.Quality = 0;
	SwapChainDesc.Windowed = TRUE;
	SwapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	UINT CreateDeviceFlags = 0;
	D3D_FEATURE_LEVEL FeatureLevel;
	const D3D_FEATURE_LEVEL FeatureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
	if (D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, CreateDeviceFlags, FeatureLevelArray, 2, D3D11_SDK_VERSION, &SwapChainDesc, &g_D3dSwapChain, &g_D3dDevice, &FeatureLevel, &g_D3dDeviceContext) != S_OK)
		return false;

	CreateRenderTarget();
	return true;
}

void gui::CleanupRenderTarget()
{
	if (g_D3dRenderTargetView) { g_D3dRenderTargetView->Release(); g_D3dRenderTargetView = NULL; }
}

void gui::CleanupDeviceD3D()
{
	CleanupRenderTarget();
	if (g_D3dSwapChain) { g_D3dSwapChain->Release(); g_D3dSwapChain = NULL; }
	if (g_D3dDeviceContext) { g_D3dDeviceContext->Release(); g_D3dDeviceContext = NULL; }
	if (g_D3dDevice) { g_D3dDevice->Release(); g_D3dDevice = NULL; }
}