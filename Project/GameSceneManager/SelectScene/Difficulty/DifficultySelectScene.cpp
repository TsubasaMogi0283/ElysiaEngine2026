#include "DifficultySelectScene.h"

#include <SelectScene/SelectScene.h>
#include <GameSceneManager.h>
#include <Input.h>
#include <MiniAudio.h>
#include <TextureManager.h>
#include <WindowsSetup.h>

#include <Easing.h>
#include <Color.h>
#include <SelectScene/Music/MusicSelectScene.h>

DifficultySelectScene::DifficultySelectScene() {
	//インスタンスの取得
	//入力
	input_ = Elysia::Input::GetInstance();
	//オーディオ
	miniAudio_ = Elysia::MiniAudio::GetInstance();
	//テクスチャ管理
	textureManager_ = Elysia::TextureManager::GetInstance();
	//ウィンドウクラス
	windowsSetup_ = Elysia::WindowsSetup::GetInstance();
}

void DifficultySelectScene::Initialize(){

	//譜面の格納データを取得
	existData_ = selectScene_->GetGameSceneManager()->GetTemporaryMusicScoreData();
	//選択時の位置はウィンドウの中心にする
	selectedJacketPositionX_ = static_cast<float_t>(windowsSetup_->GetClientSize().x / 2u);

	//フレーム
	uint32_t frameTextureHandle = textureManager_->Load("Resources/Sprite/Jacket/DifficultyFrame.png");

	//格納チェック
	//そこから表示する難易度を決める
	for (uint8_t i = 0u;i < static_cast<uint8_t>(Difficulty::Size);i++) {

		//難易度が存在していれば挿入
		if (existData_.isExistDifficultyArray[i]) {
			//格納されている数を増やしていく
			difficultyAmount_++;

			//スプライトの設定
			JacketInformation jacketSprite = {
				.mainSprite = Elysia::Sprite::Create(existData_.jacketTextureHandle),
				.frameSprite=Elysia::Sprite::Create(frameTextureHandle),
				.difficulty=static_cast<Difficulty>(i),
			};
			//アンカーポイント
			jacketSprite.mainSprite->SetAnchorPoint(ANCHOR_POINT_);
			jacketSprite.frameSprite->SetAnchorPoint(ANCHOR_POINT_);
			//スケール
			jacketSprite.mainSprite->SetScale({ .x = SELECTED_SCALE_, .y = SELECTED_SCALE_ });
			jacketSprite.frameSprite->SetScale({ .x = SELECTED_SCALE_, .y = SELECTED_SCALE_ });
			

			//難易度の色を設定
			Vector4<float_t> frameColor = {};
			switch (static_cast<Difficulty>(i)) {
			case Difficulty::Easy:
				//簡単の色を設定
				frameColor = Color::Conevert(Color::EASY);
				break;

			case Difficulty::Normal:
				//普通の色を設定
				frameColor = Color::Conevert(Color::NORMAL);
				break;

			case Difficulty::Hard:
				//難しいの色を設定
				frameColor = Color::Conevert(Color::HARD);
				break;
			}
			jacketSprite.frameSprite->SetColor(frameColor);
			//挿入
			jacketVector_.push_back(std::move(jacketSprite));
		}	
	}
	//HSVの初期化
	specialHsv_ = { .hue = 1.0f,.saturation = 1.0f,.value = 1.0f,.a = 1.0f };

	//決定
	uint32_t decideTexturehandle = textureManager_->Load("Resources/Sprite/Select/Decide.png");
	decideSprite_ = Elysia::Sprite::Create(decideTexturehandle);
	decideSprite_->SetScale({ .x = DECIDE_SCALE_,.y = DECIDE_SCALE_ });
	decideSprite_->SetAnchorPoint(ANCHOR_POINT_);
	decideSprite_->SetPosition({ .x = 1150,.y = 700 });
	//戻る
	uint32_t backTexturehandle = textureManager_->Load("Resources/Sprite/Select/Back.png");
	backSprite_ = Elysia::Sprite::Create(backTexturehandle);
	backSprite_->SetScale({ .x = RETURN_SCALE_,.y = RETURN_SCALE_ });
	backSprite_->SetAnchorPoint(ANCHOR_POINT_);
	backSprite_->SetPosition({ .x = 150,.y = 700 });

	//選択の効果音の読み込み
	selectSEHandle_ = miniAudio_->Load("Resources/Audio/SE/Select.wav");
	decideSEHandle_ = miniAudio_->Load("Resources/Audio/SE/Deside.wav");
}

void DifficultySelectScene::Update(){

	//各状態の実行
	(this->*functionTable[static_cast<size_t>(currentState_)])();
	

	for (uint8_t i = 0u; i < jacketVector_.size(); i++) {
		//現在選択中の楽曲からの番号差分
		int32_t musicDifference = static_cast<int32_t>(jacketVector_[i].difficulty) - static_cast<int32_t>(currentDifficultyNumber_);

		//座標の設定
		Vector2<float_t> position = {
			.x = static_cast<float_t>(musicDifference) * JACKET_INTERVAL_X_ + selectedJacketPositionX_ ,
			.y = JACKET_INITIAL_POSITION_Y_
		};
		jacketVector_[i].mainSprite->SetPosition(position);
		jacketVector_[i].frameSprite->SetPosition(position);
	}

	//特別の色を設定
	specialHsv_.hue += HSV_CHANGE_SCALE_ * DELTA_TIME_;
	specialHsv_.hue -= std::floor(specialHsv_.hue);
	Vector4<float_t> frameColor = Color::HsvToRgb(specialHsv_);
	for (uint8_t i = 0u; i < jacketVector_.size(); i++) {		
		if (jacketVector_[i].difficulty == Difficulty::Special) {
			jacketVector_[i].frameSprite->SetColor(frameColor);
		}
	}
}

void DifficultySelectScene::DrawSprite(){
	for (const JacketInformation& jacketSprite : jacketVector_) {
		jacketSprite.mainSprite->Draw();
		jacketSprite.frameSprite->Draw();
	}


	//決定
	decideSprite_->Draw();
	//戻る
	backSprite_->Draw();

}

void DifficultySelectScene::FadeIn(){
	//フェード
	if (selectScene_->GetGameSceneManager()->GetTransition()->SetWhiteFadeOut()) {
		currentState_ = DifficultySelectSceneState::Select;
	}

}

void DifficultySelectScene::Select(){
	//int型に変換
	int8_t currentDifficultyNumber = static_cast<int8_t>(currentDifficultyNumber_);

	//難易度の設定
	//難しく
	if (input_->IsTriggerKey(DIK_D) || input_->IsTriggerKey(DIK_RIGHT)) {
		currentDifficultyNumber++;
		miniAudio_->Play(selectSEHandle_, false);
	}
	//簡単に
	if (input_->IsTriggerKey(DIK_A) || input_->IsTriggerKey(DIK_LEFT)) {
		currentDifficultyNumber--;
		miniAudio_->Play(selectSEHandle_, false);
	}

	//範囲内にするようにする
	int8_t difficultyRange = std::clamp(currentDifficultyNumber, static_cast<int8_t>(Difficulty::Easy), difficultyAmount_);
	currentDifficultyNumber_ = static_cast<Difficulty>(difficultyRange);

	//決定
	if (input_->IsTriggerKey(DIK_RETURN)) {
		miniAudio_->Play(decideSEHandle_, false);
		currentState_ = DifficultySelectSceneState::Decide;
	}
	//楽曲選択へ戻る
	if (input_->IsTriggerKey(DIK_ESCAPE)) {
		miniAudio_->Play(decideSEHandle_, false);
		currentState_ = DifficultySelectSceneState::Return;
	}
}

void DifficultySelectScene::Decide(){

	//フェード
	if (selectScene_->GetGameSceneManager()->GetTransition()->SetCloseTransition()) {
		//デモを止める
		miniAudio_->Stop(existData_.musicHandle);

		//楽曲情報を設定
		selectScene_->GetGameSceneManager()->SetTemporaryDifficulty(static_cast<int8_t>(currentDifficultyNumber_));
		selectScene_->GetGameSceneManager()->SetTemporaryHandle(existData_.musicHandle, existData_.jacketTextureHandle);
		selectScene_->SetIsEnd();
		
	}
	
}

void DifficultySelectScene::Return(){
	//楽曲選択へ戻る
	if (selectScene_->GetGameSceneManager()->GetTransition()->SetCloseTransition()) {
		//デモを止める
		miniAudio_->Stop(existData_.musicHandle);
		selectScene_->ChangeSelectScene(std::make_unique<MusicSelectScene>());

	}
	
}
