#pragma once

/**
 * @file DifficultySelectScene.h
 * @brief 難易度選択シーンクラス
 * @author 茂木翼
 */

#include <SelectScene/BaseSelectScene.h>
#include <Hsv.h>
#include <ScoreData/Difficulty.h>
#include <ScoreData/MusicScoreData.h>

/// <summary>
/// 難易度選択シーン
/// </summary>
class DifficultySelectScene :public BaseSelectScene {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	DifficultySelectScene();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize()override;

	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	/// <summary>
	/// スプライトの描画
	/// </summary>
	void DrawSprite()override;

private:
	/// <summary>
	/// フェードイン
	/// </summary>
	void FadeIn();

	/// <summary>
	/// 選択
	/// </summary>
	void Select();
	
	/// <summary>
	/// 決定
	/// </summary>
	void Decide();
	
	/// <summary>
	/// 戻る
	/// </summary>
	void Return();

private:

	/// <summary>
	/// 各状態を実行
	/// </summary>
	typedef void (DifficultySelectScene::* function)();

	/// <summary>
	/// テーブル
	/// </summary>
	inline static void (DifficultySelectScene::* functionTable[])() = {
		&DifficultySelectScene::FadeIn,
		&DifficultySelectScene::Select,
		&DifficultySelectScene::Decide,
		&DifficultySelectScene::Return,

	};

private:

	/// <summary>
	/// スタートメインシーンの状態
	/// </summary>
	enum class DifficultySelectSceneState {
		//開けるトランジション
		FadeIn,
		//難易度選択
		Select,
		//決定
		Decide,
		//戻る
		Return,

		//この列挙体の量
		Amount,
	};

	//現在の状態
	DifficultySelectSceneState currentState_ = DifficultySelectSceneState::FadeIn;

private:
	/// <summary>
	/// ジャケット情報
	/// </summary>
	struct JacketInformation {
		//メインジャケット
		std::unique_ptr<Elysia::Sprite> mainSprite;
		//フレーム
		std::unique_ptr<Elysia::Sprite> frameSprite;
		//難易度
		Difficulty difficulty = Difficulty::Size;
	};
private:
	//HSVの変わる間隔
	const float_t HSV_CHANGE_SCALE_ = 0.5f;
	//決定UIのスケール
	const float_t DECIDE_SCALE_ = 0.8f;
	//戻るのスケール
	const float_t RETURN_SCALE_ = 0.8f;
private:
	//難易度格納チェック
	std::array<bool, static_cast<uint8_t>(Difficulty::Size)> isDataExist_ = {};
	//難易度の数だけジャケット用意
	std::vector<JacketInformation>jacketVector_ = {};
	//楽曲データ
	ExistMusicScoreData existData_ = {};


	//決定
	std::unique_ptr<Elysia::Sprite>decideSprite_ = nullptr;
	//戻る
	std::unique_ptr<Elysia::Sprite>backSprite_ = nullptr;

	//現在設定されている難易度
	Difficulty currentDifficultyNumber_ = Difficulty::Normal;
	int8_t difficultyAmount_ = -1;
	//難易度Specialの色
	Hsv specialHsv_ = {};

	//決定音
	int32_t decideSEHandle_ = -1;
	//選択音
	int32_t selectSEHandle_ = -1;

};