#include "DifficultySelectScene.h"

#include <SelectScene/SelectScene.h>
#include <GameSceneManager.h>
#include <Input.h>
#include <MiniAudio.h>
#include <TextureManager.h>

#include <Easing.h>
#include <Color.h>

DifficultySelectScene::DifficultySelectScene() {
	//インスタンスの取得
	//入力
	input_ = Elysia::Input::GetInstance();
	//オーディオ
	miniAudio_ = Elysia::MiniAudio::GetInstance();
	//テクスチャ管理
	textureManager_ = Elysia::TextureManager::GetInstance();
}

void DifficultySelectScene::Initialize(){

	//譜面の格納データを取得
	existData_ = selectScene_->GetGameSceneManager()->GetTemporaryMusicScoreData();
	//フレーム
	uint32_t frameTextureHandle = textureManager_->Load("Resources/Sprite/Jacket/DifficultyFrame.png");

	//格納チェック
	//そこから表示する難易度を決める
	for (uint8_t i = 0u;i < static_cast<uint8_t>(Difficulty::Size);i++) {

		if (existData_.isExistDifficultyArray[i]) {
			JacketInformation jacketSprite = {
				.mainSprite = Elysia::Sprite::Create(existData_.jacketTextureHandle),
				.frameSprite=Elysia::Sprite::Create(frameTextureHandle),
				.difficulty=static_cast<Difficulty>(i),
			};

			Vector4<float_t> frameColor = {};
			//難易度の色を設定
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

			case Difficulty::Special:
				//特別の色を設定
				specialHsv_.hue += 0.25f * DELTA_TIME_;
				specialHsv_.hue -= std::floor(specialHsv_.hue);
				frameColor = Color::HsvToRgb(specialHsv_);
				break;
			}
			jacketSprite.frameSprite->SetColor(frameColor);
			//挿入
			jacketVector_.push_back(std::move(jacketSprite));
		}	
	}

	//選択の効果音の読み込み
	selectSEHandle_ = miniAudio_->Load("Resources/Audio/SE/Select.wav");
	decideSEHandle_ = miniAudio_->Load("Resources/Audio/SE/Deside.wav");
}

void DifficultySelectScene::Update(){

	//各状態の実行
	(this->*functionTable[static_cast<size_t>(currentState_)])();
	
	//特別の色を設定
	specialHsv_.hue += 0.25f * DELTA_TIME_;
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
		//jacketSprite;
		jacketSprite.mainSprite->Draw();
		jacketSprite.frameSprite->Draw();

	}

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
	currentDifficultyNumber_ = static_cast<Difficulty>(currentDifficultyNumber);
	currentDifficultyNumber_ = std::clamp(currentDifficultyNumber_, Difficulty::Easy, Difficulty::Special);

	//決定
	if (input_->IsTriggerKey(DIK_RETURN)) {
		currentState_ = DifficultySelectSceneState::Decide;
	}
	//楽曲選択へ戻る
	if (input_->IsTriggerKey(DIK_ESCAPE)) {
		currentState_ = DifficultySelectSceneState::Return;
	}
}

void DifficultySelectScene::Decide(){

	//フェード
	if (selectScene_->GetGameSceneManager()->GetTransition()->SetWhiteFadeIn()) {
		//楽曲情報を設定
		selectScene_->GetGameSceneManager()->SetTemporaryDifficulty(static_cast<int8_t>(currentDifficultyNumber_));
		selectScene_->GetGameSceneManager()->SetTemporaryHandle(existData_.musicHandle, existData_.jacketTextureHandle);
		miniAudio_->Play(decideSEHandle_, false);
	}
	
}

void DifficultySelectScene::Return(){
	selectScene_->SetIsEnd();
}
