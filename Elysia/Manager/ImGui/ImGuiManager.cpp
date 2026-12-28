#include "ImGuiManager.h"

#include "WindowsSetup.h"
#include "DirectXSetup.h"
#include "SrvManager.h"
#include "RtvManager.h"


Elysia::ImGuiManager::ImGuiManager(){
	//インスタンスの取得
	//DirectX
	directXSetup_ = DirectXSetup::GetInstance();
}

void Elysia::ImGuiManager::Initialize() {

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();
	ImGuiIO& io = ImGui::GetIO();

	//フォントの設定
	std::string fontPath = "Resources/External/Font/GenShinGothic-P-Medium.ttf";
	ImFont* font = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 18.0f, NULL, io.Fonts->GetGlyphRangesJapanese());
	if (font == NULL) {
		assert(0);

	}

	ImGui_ImplWin32_Init(WindowsSetup::GetInstance()->GetHwnd());
	ImGui_ImplDX12_InitInfo initInfo = {};
	initInfo.Device = directXSetup_->GetDevice().Get();
	initInfo.CommandQueue = directXSetup_->GetCommandQueue().Get();
	initInfo.NumFramesInFlight = directXSetup_->GetSwapChain().swapChainDesc.BufferCount;
	initInfo.RTVFormat = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
	initInfo.DSVFormat = DXGI_FORMAT_UNKNOWN;
	initInfo.SrvDescriptorHeap = SrvManager::GetInstance()->GetSrvDescriptorHeap().Get();
	initInfo.SrvDescriptorAllocFn = ImGuiSrvAlloc;
	initInfo.SrvDescriptorFreeFn = ImGuiSrvFree;

	ImGui_ImplDX12_Init(&initInfo);

	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	// 任意: ウィンドウをOSウィンドウの外に出せるようにする
	//io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

	// フォントテクスチャの作成
	ImGui_ImplDX12_CreateDeviceObjects();

}

void Elysia::ImGuiManager::BeginFrame() {
	
	//フレーム始まり
	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	//ドッキング
	ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
}

void Elysia::ImGuiManager::Draw() {

	//描画
	ImGui::Render();

	//描画用のDescriptorの設定
	ID3D12DescriptorHeap* descriptorHeaps[] = { SrvManager::GetInstance()->GetSrvDescriptorHeap().Get() };
	directXSetup_->GetCommandList()->SetDescriptorHeaps(1, descriptorHeaps);
}

void Elysia::ImGuiManager::EndDraw() {
	//コマンドを積む
	//実際のcommandListのImGuiの描画コマンドを積む
	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), directXSetup_->GetCommandList().Get());
}

void Elysia::ImGuiManager::Finalize() {
	//解放
	ImGui_ImplDX12_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void Elysia::ImGuiManager::ImGuiSrvAlloc([[maybe_unused]]ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* outCpu, D3D12_GPU_DESCRIPTOR_HANDLE* outGpu){
	SrvManager* srv = SrvManager::GetInstance();
	uint32_t index = srv->Allocate("ImGuiAlloc");
	*outCpu = srv->GetCPUDescriptorHandle(index);
	*outGpu = srv->GetGPUDescriptorHandle(index);
}

void Elysia::ImGuiManager::ImGuiSrvFree([[maybe_unused]] ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu, [[maybe_unused]] D3D12_GPU_DESCRIPTOR_HANDLE gpu){
	Elysia::SrvManager* srv = Elysia::SrvManager::GetInstance();

	//ヒープ先頭からの距離でインデックスを逆算する
	D3D12_CPU_DESCRIPTOR_HANDLE start =
		srv->GetSrvDescriptorHeap()->GetCPUDescriptorHandleForHeapStart();
	UINT descriptorSize = Elysia::DirectXSetup::GetInstance()->GetDevice()->
		GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	uint32_t index = static_cast<uint32_t>((cpu.ptr - start.ptr) / descriptorSize);
	srv->Free(index);
}
