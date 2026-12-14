#include "DsvManager.h"

#include <cassert>
#include <WindowsSetup.h>
#include <DirectXSetup.h>

Elysia::DsvManager::DsvManager() {
	//インスタンスの取得
	//ウィンドウ
	windowsSetup_ = Elysia::WindowsSetup::GetInstance();
	//DirectXクラス
	directXSetup_ = Elysia::DirectXSetup::GetInstance();
}

Elysia::DsvManager* Elysia::DsvManager::GetInstance(){
    static Elysia::DsvManager dsvManager;
    return &dsvManager;
}

void Elysia::DsvManager::Initialize(){
	//リソース生成
	depthStencilResource_ = GenerateDepthStencilTextureResource(
		windowsSetup_->GetClientSize().x,
		windowsSetup_->GetClientSize().y);

	//ディスクリプタヒープの作成
	dsvDescriptorHeap_ = directXSetup_->GenerateDescriptorHeap(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1, false);

	//DSVの設定
	D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc{
		//Format 基本的にはResourceに合わせる
		.Format= DXGI_FORMAT_D24_UNORM_S8_UINT,
		//2DTexture
		.ViewDimension= D3D12_DSV_DIMENSION_TEXTURE2D,
	};
	//生成
	DirectXSetup::GetInstance()->GetDevice()->CreateDepthStencilView(
		depthStencilResource_.Get(),
		&dsvDesc,
		dsvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart());

	//ハンドルの取得
	dsvHandle_ = dsvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
}

ComPtr<ID3D12Resource> Elysia::DsvManager::GenerateDepthStencilTextureResource(const uint32_t& width, const uint32_t& height){
	D3D12_RESOURCE_DESC resourceDesc{
		//2次元
		.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
		//Textureの幅
		.Width = width,
		//Textureの高さ
		.Height = height,
		//奥行 or 配列Textureの配列数
		.DepthOrArraySize = 1,
		//mipmapの数
		.MipLevels = 1,
		//DepthStencilとして利用可能なフォーマット
		.Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
		//DepthStencilとして使う通知
		.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,
	};
	//サンプリングカウント
	resourceDesc.SampleDesc.Count = 1;


	//利用するHeapの設定
	D3D12_HEAP_PROPERTIES heapProperties{
		//VRAM上に作る
		.Type = D3D12_HEAP_TYPE_DEFAULT,
	};

	//深度値のクリア設定
	D3D12_CLEAR_VALUE depthClearValue{
		//フォーマット。Resourceと合わせる
		.Format = DXGI_FORMAT_D24_UNORM_S8_UINT,
	};
	//1.0f(最大値)でクリア
	depthClearValue.DepthStencil.Depth = 1.0f;


	//Resourceの作成
	ComPtr<ID3D12Resource> resource = nullptr;
	HRESULT hr = Elysia::DirectXSetup::GetInstance()->GetDevice()->CreateCommittedResource(
		//Heapの設定 
		&heapProperties,
		//Heapの特殊な設定。特になし。
		D3D12_HEAP_FLAG_NONE,
		//Resourceの設定
		&resourceDesc,
		//深度値を書き込む状態にしておく
		D3D12_RESOURCE_STATE_DEPTH_WRITE,
		//Clear最適値
		&depthClearValue,
		//作成するResourceポインタへのポインタ
		IID_PPV_ARGS(&resource));
	assert(SUCCEEDED(hr));

	return resource;

}
