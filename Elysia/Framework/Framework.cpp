#include "Framework.h"


#include "WindowsSetup.h"
#include "DirectXSetup.h"
#include "PipelineManager.h"
#include "ImGuiManager.h"
#include "Input.h"
#include "SrvManager.h"
#include "RtvManager.h"
#include "Audio.h"
#include "LevelDataManager.h"
#include "GlobalVariables.h"

Elysia::Framework::Framework() {

	//インスタンスの取得
	//ウィンドウ
	engineManagers_.windowsSetup_ = Elysia::WindowsSetup::GetInstance();
	//DirectX
	engineManagers_.directXSetup_ = Elysia::DirectXSetup::GetInstance();
	//SRV
	engineManagers_.srvManager_ = Elysia::SrvManager::GetInstance();
	//RTV
	engineManagers_.rtvManager_ = Elysia::RtvManager::GetInstance();
	//DSV
	engineManagers_.dsvManager_ = Elysia::DsvManager::GetInstance();
	//ImGui管理クラス
	engineManagers_.imGuiManager_ = std::make_unique<Elysia::ImGuiManager>();
	//パイプライン
	engineManagers_.pipelineManager_ = Elysia::PipelineManager::GetInstance();
	//入力
	engineManagers_.input_ = Elysia::Input::GetInstance();
	//XAudio2
	engineManagers_.audio_ = Elysia::Audio::GetInstance();
	//miniAudio
	engineManagers_.miniAudio_ = Elysia::MiniAudio::GetInstance();
	//JSON読み込み
	engineManagers_.globalVariables_ = Elysia::GlobalVariables::GetInstance();
	//レベルデータ管理クラス
	engineManagers_.levelDataManager_ = Elysia::LevelDataManager::GetInstance();
}

void Elysia::Framework::Initialize() {
	//ここでタイトルバーの名前を決めてね
	const wchar_t* TITLE_BAR_NAME = L"DA・DA・PA!!!";
	//ウィンドウのサイズを決める
	Vector2<uint16_t> windowSize = { .x = 1280, .y = 720 };

	//初期化
	//ウィンドウ
	engineManagers_.windowsSetup_->Initialize(TITLE_BAR_NAME, windowSize);

	//COMの初期化
	//COM...ComponentObjectModel、Microsoftの提唱する設計技術の１つ
	//		DirectX12も簡略化されたCOM(Nano-COM)という設計で作られている
	//COMを使用して開発されたソフトウェア部品をCOMコンポーネントと呼ぶ
	HRESULT hResult = CoInitializeEx(0, COINIT_MULTITHREADED);
	//初期化に失敗したら止める
	assert(SUCCEEDED(hResult));

	//DirectX第1初期化
	engineManagers_.directXSetup_->FirstInitialize();
	//SRV初期化
	engineManagers_.srvManager_->Initialize();
	//RTVの初期化
	engineManagers_.rtvManager_->Initialize();
	//DSVの初期化
	engineManagers_.dsvManager_->Initialize();
	///DirectX第2の初期化
	engineManagers_.directXSetup_->SecondInitialize();

#ifdef _DEBUG
	//ImGuiManagerの初期化
	engineManagers_.imGuiManager_->Initialize();
#endif

	//パイプラインの初期化
	engineManagers_.pipelineManager_->Initialize();
	//Inputの初期化
	engineManagers_.input_->Initialize();
	//XAudio2の初期化
	engineManagers_.audio_->Initialize();
	//miniAudioの初期化
	engineManagers_.miniAudio_->Initialize();
	//JSON読み込みの初期化
	engineManagers_.globalVariables_->LoadAllFile();
	//ゲームシーン管理クラスの生成
	gameSceneManager_ = std::make_unique<GameSceneManager>();
	//初期化
	gameSceneManager_->Initialize();
}

#pragma region ゲームループ内の関数

void Elysia::Framework::BeginFrame() {

	//SRVの更新
	engineManagers_.srvManager_->PreDraw();

#ifdef _DEBUG
	//ImGuiの開始
	engineManagers_.imGuiManager_->BeginFrame();
#endif
}

void Elysia::Framework::Update() {

	//グローバル変数の更新
	engineManagers_.globalVariables_->Update();
	//入力の更新
	engineManagers_.input_->Update();
	//ゲームシーンの更新
	gameSceneManager_->Update();
}

void Elysia::Framework::Draw() {

	//PostEffectの描画前処理
	gameSceneManager_->PreDrawPostEffect();
	//3Dオブジェクトの描画
	gameSceneManager_->DrawObject3D();
	//描画始め(スワップチェイン)
	engineManagers_.directXSetup_->StartDraw();
	//PostEffectの描画
	gameSceneManager_->DrawPostEffect();
	//スプライトの描画
	gameSceneManager_->DrawSprite();

#ifdef _DEBUG
	//ImGuiの描画
	engineManagers_.imGuiManager_->Draw();

#endif
}

void Elysia::Framework::EndFrame() {

#ifdef _DEBUG
	////ImGuiのフレーム終わり
	engineManagers_.imGuiManager_->EndDraw();
#endif
	//最後で切り替える
	engineManagers_.directXSetup_->EndDraw();

}
#pragma endregion


void Elysia::Framework::Finalize() {

	//レベルエディタの解放
	engineManagers_.levelDataManager_->Finalize();
	//XAudio2の解放
	engineManagers_.audio_->Finalize();
	//miniAudioの解放
	engineManagers_.miniAudio_->Finalize();
#ifdef _DEBUG
	//ImGuiの解放	
	engineManagers_.imGuiManager_->Finalize();
#endif

	//DirectXの解放
	engineManagers_.directXSetup_->Release();
	//Windowsの解放
	engineManagers_.windowsSetup_->Close();
	//ゲーム終了時にはCOMの終了処理を行っておく
	CoUninitialize();

}

void Elysia::Framework::Execute() {
	//初期化
	Initialize();

	//メインループ
	//ウィンドウの✕ボタンが押されるまでループ
	MSG msg = {};
	while (msg.message != WM_QUIT) {

		//Windowにメッセージが来てたら最優先で処理させる
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			//メッセージを送る
			engineManagers_.windowsSetup_->WindowsMSG(msg);

		} else {
			//ゲームの処理
			//フレームの開始
			BeginFrame();

			//更新処理
			Update();

			//ゲーム終了状態を取得
			isProcessEnd_ = gameSceneManager_->GetIsGameEnd();

			if (isProcessEnd_) {
				break;
			}

			//描画
			Draw();

			//フレームの終わり
			EndFrame();
		}
	}
	//解放
	Finalize();

}