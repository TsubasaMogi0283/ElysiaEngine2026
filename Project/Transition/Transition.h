#pragma once

/**
 * @file Transition.h
 * @brief トランジションクラス
 * @author 茂木翼
 */

#include <array>

#include <Sprite.h>

/// <summary>
/// ゲーム管理クラス(前方宣言)
/// </summary>
class GameManager;

/// <summary>
/// トランジション
/// </summary>
class Transition{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Transition() = default;

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize();

	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	/// <summary>
	/// スプライトの描画
	/// </summary>
	void DrawSprite();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Transition() = default;

public:
	/// <summary>
	/// 即開ける
	/// </summary>
	void ShortlyOpen();

	/// <summary>
	/// トランジションを開けるかどうかを設定
	/// </summary>
	bool SetOpenTransition();

	/// <summary>
	/// トランジションを閉めるかどうかを設定
	/// </summary>
	/// <returns></returns>
	bool SetCloseTransition();

	/// <summary>
	/// フェードイン(白)
	/// </summary>
	/// <returns>完了状態</returns>
	bool SetWhiteFadeIn();

	/// <summary>
	/// フェードアウト(白)
	/// </summary>
	/// <returns>完了状態</returns>
	bool SetWhiteFadeOut();


private:

	//トランジション用の画像の分割数
	static const uint8_t DIVIDE_NUMBER_ = 11u;
	//時間変化
	const float_t DELTA_TIME_ = 1.0f/60.0f;
private:
	//トランジションのテクスチャ
	//スプライト
	std::array<std::unique_ptr<Elysia::Sprite>, DIVIDE_NUMBER_> spriteArray_;
	uint32_t textureHandle_ = 0u;

	//白フェード
	std::unique_ptr<Elysia::Sprite>whiteFade_ = nullptr;
	float_t transparency_ = 0.0f;
	float_t transparencyT_ = 0.0f;

	//横のスケール
	float_t widthScale_ = 1.0f;
	//高さのスケール
	float_t heightScale_ = 0.0f;
	

	//開いているかどうか
	bool isOpened_ = false;
	//閉まっているかどうか
	bool isClosed_ = true;

	//トランジションの進行度
	float_t sideT_ = 0.0f;
};

