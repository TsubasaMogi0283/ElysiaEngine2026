#pragma once

/**
 * @file ImGuiManager.h
 * @brief ImGui管理クラス
 * @author 茂木翼
 */

#include <imgui.h>
#include "imgui_internal.h"
#include <imgui_impl_dx12.h>
#include <imgui_impl_win32.h>

 /// <summary>
 /// ElysiaEngine
 /// </summary>
namespace Elysia {

	/// <summary>
	/// DirectX
	/// </summary>
	class DirectXSetup;

	/// <summary>
	/// ImGui管理クラス
	/// </summary>
	class ImGuiManager final {
	public:
		/// <summary>
		/// コンストラクタ
		/// </summary>
		ImGuiManager();

		/// <summary>
		/// デストラクタ
		/// </summary>
		~ImGuiManager() = default;

	public:
		/// <summary>
		/// コピーコンストラクタ禁止
		/// </summary>
		/// <param name="imGui"></param>
		ImGuiManager(const ImGuiManager& imGui) = delete;

	public:

		/// <summary>
		/// 初期化
		/// </summary>
		void Initialize();

		/// <summary>
		/// フレーム開始
		/// </summary>
		void BeginFrame();

		/// <summary>
		/// 描画
		/// </summary>
		void Draw();

		/// <summary>
		/// 描画終わり
		/// </summary>
		void EndDraw();

		/// <summary>
		/// 解放
		/// </summary>
		void Finalize();

	private:
		/// <summary>
		/// SRV初期化用
		/// </summary>
		/// <param name="info"></param>
		/// <param name="outCpu"></param>
		/// <param name="outGpu"></param>
		static void ImGuiSrvAlloc([[maybe_unused]]ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* outCpu, D3D12_GPU_DESCRIPTOR_HANDLE* outGpu);

		/// <summary>
		/// 解放用
		/// </summary>
		static void ImGuiSrvFree([[maybe_unused]] ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu, [[maybe_unused]] D3D12_GPU_DESCRIPTOR_HANDLE gpu);
		
	private:
		//DirectXクラス
		DirectXSetup* directXSetup_ = nullptr;


	};

};

