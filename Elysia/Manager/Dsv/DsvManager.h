#pragma once

/**
 * @file DsvManager.h
 * @brief DSV管理クラス
 * @author 茂木翼
 */


#include <d3d12.h>
#include <wrl.h>
#include <cstdint>
#include <array>
#include <string>

using Microsoft::WRL::ComPtr;

/// <summary>
/// ElysiaEngine
/// </summary>
namespace Elysia {

	/// <summary>
	/// ウィンドウ
	/// </summary>
	class WindowsSetup;

	/// <summary>
	/// DirectX
	/// </summary>
	class DirectXSetup;

	/// <summary>
	/// DSV管理
	/// </summary>
	class DsvManager {
	private:
		/// <summary>
		/// コンストラクタ
		/// </summary>
		DsvManager();

		/// <summary>
		/// デストラクタ
		/// </summary>
		~DsvManager() = default;

	public:
		/// <summary>
		/// インスタンスの取得
		/// </summary>
		/// <returns>インスタンス</returns>
		static DsvManager* GetInstance();

		/// <summary>
		/// コピーコンストラクタ禁止
		/// </summary>
		/// <param name="dsvManager"></param>
		DsvManager(const DsvManager& dsvManager) = delete;

		/// <summary>
		/// 代入演算子を無効にする
		/// </summary>
		/// <param name="dsvManager"></param>
		/// <returns></returns>
		DsvManager& operator=(const DsvManager& dsvManager) = delete;
		
		/// <summary>
		/// 初期化
		/// </summary>
		void Initialize();

	public:

		/// <summary>
		/// DepthのResourceを生成する
		/// </summary>
		/// <param name="width"></param>
		/// <param name="height"></param>
		/// <returns></returns>
		static ComPtr<ID3D12Resource> GenerateDepthStencilTextureResource(const uint32_t& width, const uint32_t& height);


		/// <summary>
		/// DSVディスクリプタヒープの取得
		/// </summary>
		/// <returns>DSVディスクリプタヒープ</returns>
		inline ComPtr<ID3D12DescriptorHeap> GetDsvDescriptorHeap() const {
			return  dsvDescriptorHeap_;
		}

		/// <summary>
		/// DSVハンドルの取得
		/// </summary>
		/// <returns></returns>
		inline D3D12_CPU_DESCRIPTOR_HANDLE& GetHandle() {
			return informationArray_[0].handle;
		}

		/// <summary>
		/// DSVの生成
		/// </summary>
		/// <param name="resource">リソース</param>
		/// <param name="handle">ハンドル</param>
		void GenerateDepthStencilView(const ComPtr<ID3D12Resource>& resource, const uint32_t& handle);

		/// <summary>
		/// 番号の保存
		/// </summary>
		/// <param name="name"></param>
		/// <returns></returns>
		int8_t Allocate(const std::string& name);

	private:
		//ウィンドウ
		WindowsSetup* windowsSetup_ = nullptr;
		//DirectXクラス
		DirectXSetup* directXSetup_ = nullptr;

	private:
		//DSV
		ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap_ = nullptr;

		/// <summary>
		/// 情報
		/// </summary>
		struct DsvInformation {
			//ハンドル
			D3D12_CPU_DESCRIPTOR_HANDLE handle = {};
			//名前
			std::string name = "";
			//インデックス
			int8_t index = 0u;
		};
		//リソース
		ComPtr<ID3D12Resource> depthStencilResource_ = nullptr;

		//情報コンテナ
		int8_t index_ = -1;
		static const uint8_t INFORMATION_SIZE_ = 12u;
		std::array<DsvInformation, INFORMATION_SIZE_> informationArray_ = {};

	};
}