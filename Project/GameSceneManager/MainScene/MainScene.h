#pragma once

/**
 * @file MainScene.h
 * @brief メインシーンのクラス
 * @author 茂木翼
 */

#include <memory>
#include <array>

#include "IGameScene.h"
#include "BackTexture.h"
#include "Model.h"
#include "WorldTransform.h"
#include "Camera.h"
#include "Material.h"
#include "DirectionalLight.h"
#include "BaseMainScene.h"
#include <Audio.h>
#include <Sprite.h>
#include <ScoreData/MusicScoreData.h>
#include <Gauge/Gauge.h>
#include <Note/NoteJudgement.h>
#include <JudgementLine/JudgementLine.h>
#include <Player/Player.h>

 /// <summary>
 /// ElysiaEngine(前方宣言)
 /// </summary>
namespace Elysia {
	/// <summary>
	/// レベルエディタ
	/// </summary>
	class LevelDataManager;

	/// <summary>
	/// ゲーム管理クラス
	/// </summary>
	class GameSceneManager;

	/// <summary>
	/// テクスチャ管理クラス
	/// </summary>
	class TextureManager;

	/// <summary>
	/// モデル管理クラス
	/// </summary>
	class ModelManager;

	/// <summary>
	/// 入力クラス
	/// </summary>
	class Input;

	/// <summary>
	/// ウィンドウクラス
	/// </summary>
	class WindowsSetup;

}

/// <summary>
/// メインシーン
/// </summary>
class MainScene : public Elysia::IGameScene {
public:

	/// <summary>
	/// コンストラクタ
	/// </summary>
	MainScene();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update()override;

	/// <summary>
	/// 3Dオブジェクト
	/// </summary>
	void DrawObject3D()override;

	/// <summary>
	/// ポストエフェクト描画前
	/// </summary>
	void PreDrawPostEffect()override;

	/// <summary>
	/// ポストエフェクトの描画
	/// </summary>
	void DrawPostEffect()override;

	/// <summary>
	/// スプライト
	/// </summary>
	void DrawSprite()override;

	/// <summary>
	/// デストラクタ
	/// </summary>
	~MainScene() = default;


public:

	/// <summary>
	/// メインシーンを変更する
	/// </summary>
	/// <param name="newMainScene">新しいメインシーン</param>
	inline void ChangeMainScene(std::unique_ptr<BaseMainScene> newMainScene) {
		if (baseMainScene_ != newMainScene) {
			//新しいシーンをセット
			baseMainScene_ = std::move(newMainScene);
			//初期化
			baseMainScene_->SetMainScene(this);
			baseMainScene_->Initialize();
		}
	};

	/// <summary>
	/// ゲーム管理クラスを設定
	/// </summary>
	/// <param name="gameManager">ゲーム管理クラス</param>
	inline void SetGameManager(Elysia::GameSceneManager* gameManager) override {
		this->gameSceneManager_ = gameManager;
	}

	/// <summary>
	/// ゲーム管理クラスを取得
	/// </summary>
	/// <returns>ゲーム管理クラス</returns>
	inline Elysia::GameSceneManager* GetGameSceneManager()const {
		return gameSceneManager_;
	}

	/// <summary>
	/// 楽曲情報を取得
	/// </summary>
	/// <returns>楽曲情報</returns>
	inline MusicScoreData GetScoreData()const {
		return musicScoreData_;
	}

	/// <summary>
	/// 選択した難易度の取得
	/// </summary>
	/// <returns>難易度</returns>
	inline int8_t GetDifficulty()const {
		return difficulty_;
	}

	/// <summary>
	/// 楽曲ハンドルを取得
	/// </summary>
	/// <returns>楽曲ハンドル</returns>
	inline int32_t GetMusicHandle()const {
		return musicHandle_;
	}

	/// <summary>
	/// ジャケットテクスチャハンドルの取得
	/// </summary>
	/// <returns>ジャケットテクスチャハンドル</returns>
	inline uint32_t GetjacketTextureHandle()const {
		return jacketTextureHandle_;
	}


	/// <summary>
	/// ハイスピの設定
	/// </summary>
	/// <param name="hiSpeed">ハイスピ</param>
	inline void SetHiSpeed(const float_t& hiSpeed) {
		this->hiSpeed_ = hiSpeed;
	}

	/// <summary>
	/// ハイスピの取得
	/// </summary>
	/// <returns>ハイスピ</returns>
	inline float_t GetHiSpeed()const {
		return hiSpeed_;
	}

	/// <summary>
	/// ゲージを取得
	/// </summary>
	/// <returns></returns>
	inline Gauge* GetGauge()const {
		return gauge_.get();
	}

	/// <summary>
	/// 判定線を取得
	/// </summary>
	/// <returns></returns>
	inline JudgementLine* GetJudgementLine()const {
		return judgementLine_.get();
	}

	/// <summary>
	/// プレイヤーを取得
	/// </summary>
	/// <returns></returns>
	inline Player* GetPlayer1()const {
		return player_.get();
	}

	/// <summary>
	/// プレイヤー2を取得
	/// </summary>
	/// <returns></returns>
	inline Player* GetPlayer2()const {
		return player2_.get();
	}


private:
	/// <summary>
	/// ノーツ生成
	/// </summary>
	void GenerateNotes();

	/// <summary>
	/// 各数値をテクスチャに割り当て
	/// </summary>
	void AssignToTexture();

private:
	//入力
	Elysia::Input* input_ = nullptr;
	//ゲーム管理クラス
	Elysia::GameSceneManager* gameSceneManager_ = nullptr;
	//テクスチャ管理クラス
	Elysia::TextureManager* textureManager_ = nullptr;
	//ウィンドウ管理クラス
	Elysia::WindowsSetup* windowsSetup_ = nullptr;
	//モデル管理クラス
	Elysia::ModelManager* modelManager_ = nullptr;
	//アニメーション
	Elysia::AnimationManager* animationManager_ = nullptr;
private:
	//開始オフセット
	const float_t START_OFFSET_TIME_ = 1.0f;
	//数字のテクスチャの数
	static const uint8_t NUMBER_TEXTURE_AMOUNT_ = 10u;

	//桁関係の定数
	//スコアの桁数
	static const uint8_t SCORE_DIGIT_ = 7u;
	//コンボの桁数
	static const uint8_t COMBO_DIGIT_ = 4u;

	//一の桁
	const uint8_t ONE_DIGIT_ = 0u;
	//十の桁
	const uint8_t TEN_DIGIT_ = 1u;
	//百の桁
	const uint8_t ONE_HUNDRED_DIGIT_ = 2u;
	//千の桁
	const uint8_t ONE_THOUSAND_DIGIT_ = 3u;
	//一万の桁
	const uint8_t TEN_THOUSAND_DIGIT_ = 4u;
	//十万の桁
	const uint8_t ONE_HUNDRED_THOUSAND_DIGIT_ = 5u;
	//百万の桁
	const uint8_t ONE_MILLION_DIGIT_ = 6u;

private:

	//初期のコンボ座標
	float_t initialComboPositionY_ = 0.0f;
	//通常表示時のコンボ座標
	float_t comboDisplayPositionY_ = 0.0f;
	//初期のスコア座標
	std::array<float_t, SCORE_DIGIT_> initialScorePositionXArray_ = {};
	float_t initialScorePositionY_ = 0.0f;
	//通常表示時のスコア座標
	float_t scoreDisplayPositionY_ = 0.0f;
	//スコア座標のオフセット
	float_t scorePositionOffsetX_ = 1000.0f;
	//スコアのスケール
	float_t scoreScale_ = 0.5f;
	//数のサイズ
	Vector2<float_t> numberTextureSize_ = { .x = 0.0f, .y = 0.0f };

private:
	/// <summary>
	/// UI情報
	/// </summary>
	struct UIInformation {
		//UI用のスプライト
		std::unique_ptr<Elysia::Sprite>sprite;
		//スプライトの座標
		Vector2<float_t> position;
		//値
		uint16_t value;
		//テクスチャハンドル
		uint32_t textureHandle;
	};

public:
	
	/// <summary>
	/// コンボの初期座標を取得
	/// </summary>
	/// <returns>初期座標</returns>
	inline float_t GetInitialComboPositionY()const {
		return initialComboPositionY_;
	}

	/// <summary>
	/// スコアの初期Y座標を取得
	/// </summary>
	/// <returns>初期Y座標</returns>
	inline float_t GetInitialScorePositionY()const {
		return initialScorePositionY_;
	}

	/// <summary>
	/// スコアの通常表示座標を取得
	/// </summary>
	/// <returns>スコアの通常表示座標</returns>
	inline float_t GetScoreDisplayPositionY()const {
		return scoreDisplayPositionY_;
	}

	/// <summary>
	/// スコアの座標を設定
	/// </summary>
	/// <param name="position">座標</param>
	inline void SetScorePositionsY(const float_t& positionY) {
		for (uint8_t i = 0u; i < SCORE_DIGIT_; i++) {
			this->scoreArray_[i].sprite->SetPosition({initialScorePositionXArray_[i], positionY});
		}
	}

	/// <summary>
	/// コンボのY座標を設定
	/// </summary>
	/// <param name="positionY">Y座標</param>
	inline void SetComboPositionsY(const uint16_t& positionY) {
		for (uint8_t i = 0u; i < COMBO_DIGIT_; i++) {
			this->comboArray_[i].position.y = positionY;
		}
	}

	/// <summary>
	/// 記録の一時保存
	/// </summary>
	/// <param name="temporaryRecord">記録</param>
	inline void SetTemporaryRecord(const NoteJudgement::Record& record) {
		this->temporaryRecord_ = record;
	}

	/// <summary>
	/// 一時保存した記録を取得
	/// </summary>
	/// <returns>記録</returns>
	inline NoteJudgement::Record GetTemporaryRecord()const {
		return temporaryRecord_;
	}

	/// <summary>
	/// カメラの取得
	/// </summary>
	/// <returns></returns>
	inline Camera GetCamera()const {
		return camera_;
	}

	/// <summary>
	/// 中止設定
	/// </summary>
	inline void SetIsQuit() {
		this->isQuit_ = true;
	}

	/// <summary>
	/// 中止状態を取得
	/// </summary>
	/// <returns></returns>
	inline bool GetIsQuit()const {
		return isQuit_;
	}

private:
	//背景
	std::unique_ptr<Elysia::BackTexture>backTexture_ = nullptr;
	//カメラ
	Camera camera_ = {};
	//平行光源
	DirectionalLight directionalLight_ = {};
	//メインシーンの中で細かく分けるための変数
	std::unique_ptr<BaseMainScene> baseMainScene_ = nullptr;

	//一時保管場所から取得用
	//譜面データ
	MusicScoreData musicScoreData_ = {};
	//難易度
	int8_t difficulty_ = 0;
	//ハンドル
	int32_t musicHandle_ = 0u;
	uint32_t jacketTextureHandle_ = 0u;

	
	//ハイスピ
	float_t hiSpeed_ = 2.0f;
private:
	//メインシーン共通部分
	//UI
	//数字のテクスチャハンドル
	std::array<uint32_t, NUMBER_TEXTURE_AMOUNT_>numberTextureHandlesArray = {};
	
	//スコア
	std::array<UIInformation, SCORE_DIGIT_>scoreArray_ = {};
	//コンボ
	std::array<UIInformation, COMBO_DIGIT_>comboArray_ = {};
	//ゲージ
	std::unique_ptr<Gauge>gauge_ = nullptr;
	//判定線
	std::unique_ptr<JudgementLine> judgementLine_ = nullptr;
	//プレイヤー
	std::unique_ptr<Player> player_ = nullptr;
	//
	std::unique_ptr<Player> player2_ = nullptr;

	//演奏中止
	bool isQuit_ = false;

	//一時記録用
	NoteJudgement::Record temporaryRecord_ = {};
};