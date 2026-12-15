#include "LuminanceBasedOutline.h"

#include "WindowsSetup.h"
#include "PipelineManager.h"
#include "TextureManager.h"
#include <SrvManager.h>
#include "RtvManager.h"
#include <DsvManager.h>

Elysia::LuminanceBasedOutline::LuminanceBasedOutline(){
	//DirectXクラスの取得
	directXSetup_ = Elysia::DirectXSetup::GetInstance();
	//パイプライン管理クラスの取得
	pipelineManager_ = Elysia::PipelineManager::GetInstance();
	//RTV管理クラスの取得
	rtvManager_ = Elysia::RtvManager::GetInstance();
	//SRV管理クラスの取得
	srvManager_ = Elysia::SrvManager::GetInstance();
	//DSV管理クラス
	dsvManager_ = Elysia::DsvManager::GetInstance();
}

void Elysia::LuminanceBasedOutline::Initialize(){
	//RTV
	const Vector4 RENDER_TARGET_CLEAR_VALUE = { 0.1f,0.1f,0.7f,1.0f };
	//リソースの生成
	rtvResource_ = rtvManager_->CreateRenderTextureResource(DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, RENDER_TARGET_CLEAR_VALUE);
	//ハンドル
	rtvHandle_ = rtvManager_->Allocate("LuminanceBasedOutLine");
	//生成
	rtvManager_->GenerateRenderTargetView(rtvResource_, rtvHandle_);


	//SRV
	//ハンドル
	srvHandle_ = srvManager_->Allocate();
	//生成
	srvManager_->CreateSRVForRenderTexture(rtvResource_.Get(), srvHandle_);
}

void Elysia::LuminanceBasedOutline::PreDraw(){
	
	const float_t RENDER_TARGET_CLEAR_VALUE[] = { 0.1f,0.1f,0.7f,1.0f };
	//RT
	directXSetup_->GetCommandList()->OMSetRenderTargets(
		1u, &rtvManager_->GetRtvHandle(rtvHandle_), false, &dsvManager_->GetHandle());
	//クリア
	directXSetup_->GetCommandList()->ClearRenderTargetView(
		rtvManager_->GetRtvHandle(rtvHandle_), RENDER_TARGET_CLEAR_VALUE, 0u, nullptr);
	//DSV
	directXSetup_->GetCommandList()->ClearDepthStencilView(
		dsvManager_->GetHandle(), D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0u, 0u, nullptr);

	//ビューポート
	directXSetup_->GenerateViewport(WindowsSetup::GetInstance()->GetClientSize().x, WindowsSetup::GetInstance()->GetClientSize().y);
	//シザー矩形 
	directXSetup_->GenerateScissor(WindowsSetup::GetInstance()->GetClientSize().x, WindowsSetup::GetInstance()->GetClientSize().y);

}

void Elysia::LuminanceBasedOutline::Draw(){
	//ResourceBarrierを張る
	directXSetup_->SetResourceBarrier(
		rtvResource_.Get(),
		D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);


	//パイプラインの設定
	directXSetup_->GetCommandList()->SetGraphicsRootSignature(pipelineManager_->GetLuminanceBasedOutlineRootSignature().Get());
	directXSetup_->GetCommandList()->SetPipelineState(pipelineManager_->GetLuminanceBasedOutlineGraphicsPipelineState().Get());
	//形状を設定。PSOに設定しているものとはまた別。同じものを設定すると考えよう
	directXSetup_->GetCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	//SRV
	srvManager_->SetGraphicsRootDescriptorTable(0u, srvHandle_);
	//描画(DrawCall)３頂点で１つのインスタンス。
	directXSetup_->GetCommandList()->DrawInstanced(3u, 1u, 0u, 0u);
	
	//ResourceBarrierを張る
	directXSetup_->SetResourceBarrier(
		rtvResource_.Get(),
		D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

}
