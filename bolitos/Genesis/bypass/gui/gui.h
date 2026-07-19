#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS

#include <Windows.h>
#include <dwmapi.h>

#include <d3d11.h>
#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")
#include <iostream>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_freetype.h"
#include "imgui/imgui_custom.h"
#include "imgui/imspinner.h"
class gui
{
public:

	char username[50] = "";
	char password[50] = "";

	bool m_login = true;
	bool m_bypass = false;
	bool m_inject = false;
	bool m_destruct = false;

	ImVec2 size = ImVec2(500, 450);

	void initialize();
	void overlay();
private:
	HWND hWnd;

	std::string selected;

	ID3D11Device* g_D3dDevice;
	ID3D11DeviceContext* g_D3dDeviceContext;
	IDXGISwapChain* g_D3dSwapChain;
	ID3D11RenderTargetView* g_D3dRenderTargetView;

	ID3D11ShaderResourceView* pic_logo = nullptr;
	ID3D11ShaderResourceView* pic_skript = nullptr;
	ID3D11ShaderResourceView* pic_gosth = nullptr;

	D3DX11_IMAGE_LOAD_INFO info;
	ID3DX11ThreadPump* pump{ nullptr };

	static LRESULT __stdcall WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	bool CreateDeviceD3D(HWND hWnd);
	void CreateRenderTarget();
	void CleanupRenderTarget();
	void CleanupDeviceD3D();
	void render_blur(HWND hwnd);

	void mouse_move();

	void init_style();

	void login();
	void bypass();
	void inject();
	void destruct();

	RECT rc = { 0 };
};

