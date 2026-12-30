#include "PlayMainScene.h"

#include <imgui.h>

#include <Input.h>
#include <MiniAudio.h>
#include <ModelManager.h>
#include <MainScene/MainScene.h>
#include "GameSceneManager.h"
#include <MainScene/End/EndMainScene.h>
#include <Windows/WindowsSetup.h>
#include <TextureManager.h>
#include <Note/Long/HighPass/HighPassLongNote.h>
#include <Easing.h>

PlayMainScene::PlayMainScene() {
	//ウィンドウの設定
	windowsSetup_ = Elysia::WindowsSetup::GetInstance();
	//入力
	input_ = Elysia::Input::GetInstance();
	//オーディオ
	miniAudio_ = Elysia::MiniAudio::GetInstance();
	//モデル管理クラス
	modelManager_ = Elysia::ModelManager::GetInstance();
	//テクスチャ管理クラス
	textureManager_ = Elysia::TextureManager::GetInstance();
}

void PlayMainScene::Initialize() {
	//メインシーンの空チェック
	assert(mainScene_);

	//譜面データを取得
	musicScoreData_ = mainScene_->GetScoreData();
	difficulty_ = mainScene_->GetDifficulty();
	musicHandle_ = mainScene_->GetMusicHandle();
	jacketTextureHandle_ = mainScene_->GetjacketTextureHandle();

	//ノーマルタップノーツのモデルを読み込む
	uint32_t normalNoteModelHandle = modelManager_->Load("Resources/Model/Sample/Cube", "Cube.obj");

#pragma region ノーツの生成

	//通常ノーツの生成
	for (uint8_t i = 0u; i < NORMAL_NOTE_AMOUNT_; i++) {
		std::unique_ptr<NormalTapNote> normalTapNote = std::make_unique<NormalTapNote>();
		//初期化
		normalTapNote->Initialize(normalNoteModelHandle);
		normalTapNote->SetInitialPositionX(NOTE_INITIAL_POSITION_.x);
		normalTapNote->SetJudgmentPositionX(mainScene_->GetJudgementLine()->GetJudgementPositionX());
		//挿入
		normalTapNoteArray_[i] = std::move(normalTapNote);
	}

	//ハイパスロングノーツの生成
	for (uint8_t i = 0u; i < HI_PASS_LONG_NOTE_AMOUNT_; i++) {
		std::unique_ptr<HighPassLongNote> hiPassLongNote = std::make_unique<HighPassLongNote>();
		//初期化
		hiPassLongNote->Initialize(normalNoteModelHandle);
		hiPassLongNote->SetInitialPositionX(NOTE_INITIAL_POSITION_.x);
		hiPassLongNote->SetJudgmentPositionX(mainScene_->GetJudgementLine()->GetJudgementPositionX());
		//挿入
		highPassLongNoteArray_[i] = std::move(hiPassLongNote);
	}

	//ローパスロングノーツの生成
	for (uint8_t i = 0u; i < LOW_PASS_LONG_NOTE_AMOUNT_; i++) {
		std::unique_ptr<LowPassLongNote> lowPassLongNote = std::make_unique<LowPassLongNote>();
		//初期化
		lowPassLongNote->Initialize(normalNoteModelHandle);
		lowPassLongNote->SetInitialPositionX(NOTE_INITIAL_POSITION_.x);
		lowPassLongNote->SetJudgmentPositionX(mainScene_->GetJudgementLine()->GetJudgementPositionX());
		//挿入
		lowPassLongNoteArray_[i] = std::move(lowPassLongNote);
	}

	//トランスゲート8分ロングノーツの生成
	for (uint8_t i = 0u; i < TRANS_GATE_EIGHTH_LONG_NOTE_AMOUNT_; i++) {
		std::unique_ptr<TranceGateEighthLongNote> tranceGateEighthLongNote = std::make_unique<TranceGateEighthLongNote>();
		//初期化
		tranceGateEighthLongNote->Initialize(normalNoteModelHandle);
		tranceGateEighthLongNote->SetInitialPositionX(NOTE_INITIAL_POSITION_.x);
		tranceGateEighthLongNote->SetJudgmentPositionX(mainScene_->GetJudgementLine()->GetJudgementPositionX());
		//挿入
		transGateEighthLongNoteArray_[i] = std::move(tranceGateEighthLongNote);
	}

	//トランスゲート16分ロングノーツの生成
	for (uint8_t i = 0u; i < TRANS_GATE_SIXTEENTH_LONG_NOTE_AMOUNT_; i++) {
		std::unique_ptr<TranceGateSixteenthLongNote> tranceGateSixteenthLongNote = std::make_unique<TranceGateSixteenthLongNote>();
		//初期化
		tranceGateSixteenthLongNote->Initialize(normalNoteModelHandle);
		tranceGateSixteenthLongNote->SetInitialPositionX(NOTE_INITIAL_POSITION_.x);
		tranceGateSixteenthLongNote->SetJudgmentPositionX(mainScene_->GetJudgementLine()->GetJudgementPositionX());
		//挿入
		transGateSixteenthLongNoteArray_[i] = std::move(tranceGateSixteenthLongNote);
	}

#pragma endregion	

#pragma region ポーズ
	//ポーズ
	uint32_t blackTextureHandle = textureManager_->Load("Resources/Sprite/Back/Black.png");
	//カウントダウン用のテクスチャハンドルを読み込む
	std::vector<uint32_t>numberTextureHandleVector = {};
	//何秒
	uint8_t countNumber = 3u;
	//カウントダウンの読み込み
	for (uint8_t i = 0u; i < countNumber; i++) {
		numberTextureHandleVector.push_back(textureManager_->Load("Resources/Sprite/Number/CountDown/" + std::to_string(i + 1u) + ".png"));
	}
	//ポーズのアセット
	pauseAsset_ = std::make_unique<PauseAsset>();
	pauseAsset_->Initilaize(blackTextureHandle, numberTextureHandleVector);

#pragma endregion

	//レーンの座標を取得
	for (uint8_t i = 0u; i < static_cast<uint8_t>(NoteLane::Place::Size); i++) {
		lanePositionY_.push_back(mainScene_->GetJudgementLine()->GetLanePosition()[i]);
		laneConditionArray_[i].place = static_cast<NoteLane::Place>(i);
	}


	//パーティクルのテクスチャの読み込み
	perfectParticleTextureHandle_ = textureManager_->Load("Resources/Sprite/Particle/PerfectParticle.png");
	greatPartucleTextureHandle_ = textureManager_->Load("Resources/Sprite/Particle/GreatParticle.png");
	goodPartucleTextureHandle_ = textureManager_->Load("Resources/External/Texture/Circle/circle.png");

	//パーティクルの生成
	for (uint8_t i = 0u; i < PARTICLE_AMOUNT_; i++) {
		const std::string perfectParticleName = "PerfectParticle" + std::to_string(i);
		perfectParticleArray_[i] = Elysia::Particle3D::Create(ParticleMoveType::NormalRelease, perfectParticleName);
		perfectParticleArray_[i]->SetIsDynamicReleaseMode(true);
		perfectParticleArray_[i]->TextureOverride(perfectParticleTextureHandle_);

		perfectParticleArray_[i]->SetTranslate({
			.x = mainScene_->GetJudgementLine()->GetJudgementPositionX(),
			.y = lanePositionY_[i],
			.z = 0.0f });
		perfectParticleArray_[i]->SetCount(10);

		const std::string greatParticleName = "GreatParticle" + std::to_string(i);
		greatParticleArray_[i] = Elysia::Particle3D::Create(ParticleMoveType::NormalRelease, greatParticleName);
		greatParticleArray_[i]->TextureOverride(greatPartucleTextureHandle_);
		greatParticleArray_[i]->SetIsDynamicReleaseMode(true);
		greatParticleArray_[i]->SetTranslate({
			.x = mainScene_->GetJudgementLine()->GetJudgementPositionX(),
			.y = lanePositionY_[i],
			.z = 0.0f });
		greatParticleArray_[i]->SetCount(5);

		const std::string goodParticleName = "GoodParticle" + std::to_string(i);
		goodParticleArray_[i] = Elysia::Particle3D::Create(ParticleMoveType::NormalRelease, goodParticleName);
		goodParticleArray_[i]->TextureOverride(goodPartucleTextureHandle_);
		goodParticleArray_[i]->SetIsDynamicReleaseMode(true);
		goodParticleArray_[i]->SetTranslate({
			.x = mainScene_->GetJudgementLine()->GetJudgementPositionX(),
			.y = lanePositionY_[i],
			.z = 0.0f });
		goodParticleArray_[i]->SetCount(5);
	}


	std::array<int32_t, PauseIcon::Size> pauseIconTextureHandleArray = {};
	pauseIconTextureHandleArray[PauseIcon::Restart] = textureManager_->Load("Resources/Sprite/Pause/Restart.png");
	pauseIconTextureHandleArray[PauseIcon::Retry] = textureManager_->Load("Resources/Sprite/Pause/Retry.png");
	pauseIconTextureHandleArray[PauseIcon::Quit] = textureManager_->Load("Resources/Sprite/Pause/Quit.png");
	float_t iconSize = textureManager_->GetTextureSize(pauseIconTextureHandleArray[PauseIcon::Restart]).x;
	float_t iconInterval = iconSize + 20.0f;

	//開始位置
	const float_t START_POSITION_X = static_cast<float_t>(windowsSetup_->GetClientSize().x / 2.0f - iconSize);
	for (int32_t i = 0; i < PauseIcon::Size; i++) {
		//生成
		pauseSpriteArray_[i] = Elysia::Sprite::Create(pauseIconTextureHandleArray[i]);
		//座標の設定
		Vector2 <float_t> position = {
			.x = static_cast<float_t>(i) * iconInterval + START_POSITION_X,
			.y = static_cast<float_t>(windowsSetup_->GetClientSize().y / 2.0f)};
		pauseSpriteArray_[i]->SetPosition(position);
		//アンカーポイントの設定
		pauseSpriteArray_[i]->SetAnchorPoint({ .x = 0.5f,.y = 0.5f });

	}

	//タップハンドル
	tapSeHandle_ = miniAudio_->Load("Resources/Audio/SE/Tap/NormalTap.wav");
	miniAudio_->ChangeVolume(tapSeHandle_, 4.0f);
	//失敗
	missSeHandle_ = miniAudio_->Load("Resources/Audio/SE/Tap/Impact.wav");

	//楽曲の再生
	miniAudio_->Play(musicHandle_, false);
	musicLength_ = miniAudio_->GetLength(musicHandle_);
}

void PlayMainScene::Update() {
	//再生時間を取得
	musicTime_ = miniAudio_->GetPlayCurrentTime(musicHandle_);
	//楽曲を再生し終わったとき
	if (miniAudio_->GetIsEnd(musicHandle_)) {
		isPlay_ = false;
	}

	//プレイ中
	if (isPlay_) {

		//入力処理
		//上
		Touch(laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Up)], DIK_R, DIK_I);
		//下
		Touch(laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Down)], DIK_F, DIK_J);

		//譜面の流れる処理
		//上
		NoteFlow(musicScoreData_.upInformation, laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Up)]);
		//下
		NoteFlow(musicScoreData_.downInformation, laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Down)]);

		//UIの更新
		mainScene_->GetJudgementLine()->UpdateSprite(mainScene_->GetCamera());

		//ポーズ処理
		Pause();

		//最大継続コンボ更新
		if (record_.maxCombo <= record_.combo) {
			record_.maxCombo = record_.combo;
		}
		//記録
		mainScene_->SetTemporaryRecord(record_);

	}
	else {
		//楽曲停止
		miniAudio_->Stop(musicHandle_);
		//終了シーンへ
		mainScene_->ChangeMainScene(std::make_unique<EndMainScene>());
		return;
	}


#ifdef _DEBUG

	ImGui::Begin("プレイシーン");
	ImGui::Checkbox("上ボタン", &laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Up)].isHit);
	ImGui::Checkbox("下ボタン", &laneConditionArray_[static_cast<uint8_t>(NoteLane::Place::Down)].isHit);
	int32_t perfect = static_cast<int32_t>(record_.perfect);
	int32_t great = static_cast<int32_t>(record_.great);
	int32_t good = static_cast<int32_t>(record_.good);
	int32_t miss = static_cast<int32_t>(record_.miss);
	int32_t combo = static_cast<int32_t>(record_.combo);
	int32_t maxCombo = static_cast<int32_t>(record_.maxCombo);
	int32_t score = static_cast<int32_t>(record_.score);

	ImGui::InputInt("Perfect", &perfect);
	ImGui::InputInt("Great", &great);
	ImGui::InputInt("Good", &good);
	ImGui::InputInt("Miss", &miss);
	ImGui::InputInt("Combo", &combo);
	ImGui::InputInt("MaxCombo", &maxCombo);
	ImGui::InputInt("Score", &score);
	ImGui::InputFloat("楽曲再生時間", &musicTime_);
	ImGui::InputFloat("楽曲の長さ", &musicLength_);
	if (ImGui::TreeNode("判定")) {

		ImGui::TreePop();
	}

	if (ImGui::TreeNode("上レーン")) {
		for (uint32_t i = 0u; i < NORMAL_NOTE_AMOUNT_; i++) {
			bool isUsed = normalTapNoteArray_[i]->GetIsUsed();
			if (isUsed) {
				float_t startTime = normalTapNoteArray_[i]->GetStartMoveTime();
				float_t arriveTime = normalTapNoteArray_[i]->GetArriveLineTime();
				ImGui::Checkbox("使用中", &isUsed);
				ImGui::InputFloat("移動開始時間", &startTime);
				ImGui::InputFloat("到達時間", &arriveTime);
			}
		}
		ImGui::TreePop();
	}
	ImGui::End();

	//デバッグ用でNを押したらプレイシーンへ
	if (input_->IsTriggerKey(DIK_M)) {
		mainScene_->ChangeMainScene(std::make_unique<EndMainScene>());
	}

#endif // _DEBUG

}

void PlayMainScene::DrawObject3D(const Camera& camera, const BaseLight& baseLight) {

	//通常ノーツの設定
	for (uint8_t i = 0u; i < NORMAL_NOTE_AMOUNT_; i++) {
		if (normalTapNoteArray_[i]->GetIsUsed()) {
			normalTapNoteArray_[i]->DrawObject3D(camera, baseLight);
		}
	}

	//ハイパスロングノーツの設定
	for (uint8_t i = 0u; i < HI_PASS_LONG_NOTE_AMOUNT_; i++) {
		if (highPassLongNoteArray_[i]->GetIsUsed()) {
			highPassLongNoteArray_[i]->DrawObject3D(camera, baseLight);
		}
	}

	//ローパスロングノーツの設定
	for (uint8_t i = 0u; i < LOW_PASS_LONG_NOTE_AMOUNT_; i++) {
		if (lowPassLongNoteArray_[i]->GetIsUsed()) {
			lowPassLongNoteArray_[i]->DrawObject3D(camera, baseLight);
		}
	}

	//トランスゲート8分ロングノーツの設定
	for (uint8_t i = 0u; i < TRANS_GATE_EIGHTH_LONG_NOTE_AMOUNT_; i++) {
		if (transGateEighthLongNoteArray_[i]->GetIsUsed()) {
			transGateEighthLongNoteArray_[i]->DrawObject3D(camera, baseLight);
		}
	}

	//トランスゲート16分ロングノーツの設定
	for (uint8_t i = 0u; i < TRANS_GATE_SIXTEENTH_LONG_NOTE_AMOUNT_; i++) {
		if (transGateSixteenthLongNoteArray_[i]->GetIsUsed()) {
			transGateSixteenthLongNoteArray_[i]->DrawObject3D(camera, baseLight);
		}
	}
	//判定のパーティクル
	for (uint8_t i = 0u; i < PARTICLE_AMOUNT_; i++) {
		perfectParticleArray_[i]->Draw(camera, baseLight);
		greatParticleArray_[i]->Draw(camera, baseLight);
		goodParticleArray_[i]->Draw(camera, baseLight);
	}
}

void PlayMainScene::DrawSprite() {


	//ポーズ中
	if (isPause_) {
		//アセットの描画
		pauseAsset_->Draw();
		//ポーズ時のアイコンの描画
		if (!pauseAsset_->GetIsCountDown()) {
			for (int32_t i = 0; i < PauseIcon::Size; i++) {
				pauseSpriteArray_[i]->Draw();
			}
		}
	}
	//プレイ中
	else {
		//判定UIの表示
		mainScene_->GetJudgementLine()->DrawSprite();
	}
}

void PlayMainScene::NoteFlow(std::vector<NoteInformation>& noteInformations, LaneCondition& laneCondition) {
	int32_t closestNoteIndex = -1;
	for (size_t i = 0u; i < noteInformations.size(); i++) {
		NoteInformation& startNote = noteInformations[i];

		//判定済みは処理せず次へ
		if (startNote.isJudged) {
			continue;
		}
		//まだ動き始める時間になっていないので処理をしない
		if (startNote.startMoveTime > musicTime_) {
			break;
		}

		if (!startNote.isAssigned) {
			//ノーツの種類によってオブジェクトプールから割り当てる
			switch (startNote.type) {
			case NoteType::NormalTap:
				//通常ノーツの設定
				for (uint8_t j = 0u; j < NORMAL_NOTE_AMOUNT_; j++) {
					//未使用時
					if (!normalTapNoteArray_[j]->GetIsUsed()) {
						//Y座標の設定
						normalTapNoteArray_[j]->SetLanePositionY(lanePositionY_[static_cast<uint8_t>(startNote.place)]);
						//開始時間を設定
						normalTapNoteArray_[j]->SetStartMoveTime(startNote.startMoveTime);
						//到着時間を設定
						normalTapNoteArray_[j]->SetArriveLineTime(startNote.arriveLineTime);
						//使用中に設定
						normalTapNoteArray_[j]->SetIsUsed(true);
						//インデックスを保存
						normalTapNoteArray_[j]->SetPoolIndex(j);
						startNote.poolIndex = j;
						//割り当て済みにする
						startNote.isAssigned = true;
						break;
					}
				}
				break;

			case NoteType::HiPassLongStart:
				for (uint8_t j = 0u; j < HI_PASS_LONG_NOTE_AMOUNT_; j++) {
					//未使用時
					if (!highPassLongNoteArray_[j]->GetIsUsed()) {
						//Y座標の設定
						highPassLongNoteArray_[j]->SetLanePositionY(lanePositionY_[static_cast<uint8_t>(startNote.place)]);
						//開始時間を設定
						highPassLongNoteArray_[j]->SetStartMoveTime(startNote.startMoveTime);
						//到着時間を設定
						highPassLongNoteArray_[j]->SetArriveLineTime(startNote.arriveLineTime);
						//使用中に設定
						highPassLongNoteArray_[j]->SetIsUsed(true);
						//インデックスを保存
						highPassLongNoteArray_[j]->SetPoolIndex(j);
						//終点ノーツを探す
						for (size_t k = i; k < noteInformations.size(); k++) {
							if (noteInformations[k].type == NoteType::LongEnd) {
								//移動開始時間と到着時間を設定
								startNote.endStartMoveTime_ = noteInformations[k].startMoveTime;
								startNote.endArriveMoveTime_ = noteInformations[k].arriveLineTime;
								highPassLongNoteArray_[j]->SetEndStartMoveTime(startNote.endStartMoveTime_);
								highPassLongNoteArray_[j]->SetEndArriveLineTime(startNote.endArriveMoveTime_);
								break;
							}
						}
						//オブジェクトプールを記録する
						startNote.poolIndex = j;
						//割り当て済みにする
						startNote.isAssigned = true;
						break;
					}
				}
				break;

			case NoteType::LowPassLongStart:
				for (uint8_t j = 0u; j < LOW_PASS_LONG_NOTE_AMOUNT_; j++) {
					//未使用時
					if (!lowPassLongNoteArray_[j]->GetIsUsed()) {
						//Y座標の設定
						lowPassLongNoteArray_[j]->SetLanePositionY(lanePositionY_[static_cast<uint8_t>(startNote.place)]);
						//開始時間を設定
						lowPassLongNoteArray_[j]->SetStartMoveTime(startNote.startMoveTime);
						//到着時間を設定
						lowPassLongNoteArray_[j]->SetArriveLineTime(startNote.arriveLineTime);
						//使用中に設定
						lowPassLongNoteArray_[j]->SetIsUsed(true);
						//インデックスを保存
						lowPassLongNoteArray_[j]->SetPoolIndex(j);
						startNote.poolIndex = j;
						//割り当て済みにする
						startNote.isAssigned = true;
						break;
					}
				}
				break;

			case NoteType::TranceGate8LongStart:
				for (uint8_t j = 0u; j < TRANS_GATE_EIGHTH_LONG_NOTE_AMOUNT_; j++) {
					//未使用時
					if (!transGateEighthLongNoteArray_[j]->GetIsUsed()) {
						//Y座標の設定
						transGateEighthLongNoteArray_[j]->SetLanePositionY(lanePositionY_[static_cast<uint8_t>(startNote.place)]);
						//開始時間を設定
						transGateEighthLongNoteArray_[j]->SetStartMoveTime(startNote.startMoveTime);
						//到着時間を設定
						transGateEighthLongNoteArray_[j]->SetArriveLineTime(startNote.arriveLineTime);
						//使用中に設定
						transGateEighthLongNoteArray_[j]->SetIsUsed(true);
						//インデックスを保存
						transGateEighthLongNoteArray_[j]->SetPoolIndex(j);
						startNote.poolIndex = j;
						//割り当て済みにする
						startNote.isAssigned = true;
						break;
					}
				}
				break;

			case NoteType::TranceGate16LongStart:
				for (uint8_t j = 0u; j < TRANS_GATE_SIXTEENTH_LONG_NOTE_AMOUNT_; j++) {
					//未使用時
					if (!transGateSixteenthLongNoteArray_[j]->GetIsUsed()) {
						//Y座標の設定
						transGateSixteenthLongNoteArray_[j]->SetLanePositionY(lanePositionY_[static_cast<uint8_t>(startNote.place)]);
						//開始時間を設定
						transGateSixteenthLongNoteArray_[j]->SetStartMoveTime(startNote.startMoveTime);
						//到着時間を設定
						transGateSixteenthLongNoteArray_[j]->SetArriveLineTime(startNote.arriveLineTime);
						//使用中に設定
						transGateSixteenthLongNoteArray_[j]->SetIsUsed(true);
						//インデックスを保存
						transGateSixteenthLongNoteArray_[j]->SetPoolIndex(j);
						startNote.poolIndex = j;
						//割り当て済みにする
						startNote.isAssigned = true;
						break;
					}
				}
				break;
			}
		}

		//タップ系
		if (startNote.type == NoteType::NormalTap) {
			//入力されたとき
			if (laneCondition.isHit) {
				//最も近いノーツのインデックスを記録
				closestNoteIndex = static_cast<int32_t>(i);
				break;
			}

			//見過ごし用
			float_t overlookValue = musicTime_ - startNote.arriveLineTime;
			if (overlookValue >= NoteJudgement::Time::MISS) {

				//効果音再生
				miniAudio_->Play(missSeHandle_, false);

				//ミス
				startNote.judgement = NoteJudgement::Selection::Miss;
				//ミスのUIを出す
				mainScene_->GetJudgementLine()->SetReleaseUI(startNote.place, startNote.judgement);
				record_.miss++;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(startNote.judgement));
				record_.combo = 0u;
				//判定が確定したらフラグを立てる
				startNote.isJudged = true;
			}
		}
		//ロング系
		else if (startNote.type == NoteType::HiPassLongStart) {

			//入力されたとき
			if (laneCondition.isHold) {
				//最も近いノーツのインデックスを記録
				closestNoteIndex = static_cast<int32_t>(i);
				break;
			}

			//見過ごし用
			//開始が指定した時間を超えたらミス
			float_t overlookValue = musicTime_ - startNote.arriveLineTime;
			if (overlookValue >= NoteJudgement::Time::MISS) {
				//効果音再生
				miniAudio_->Play(missSeHandle_, false);

				//ミス
				startNote.judgement = NoteJudgement::Selection::Miss;
				record_.miss++;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(startNote.judgement));
				record_.combo = 0u;
				//判定が確定したらフラグを立てる
				startNote.isJudged = true;
				//未使用に戻す
				//また初期値に戻す
				highPassLongNoteArray_[startNote.poolIndex]->SetIsUsed(false);
				highPassLongNoteArray_[startNote.poolIndex]->SetPoolIndex(-1);
				startNote.poolIndex = -1;
			}
		}
	}

	//近いノーツを判定
	if (closestNoteIndex != -1) {
		//対象のノーツ
		NoteInformation& targetNote = noteInformations[closestNoteIndex];
		//判定時間の差分(絶対値)
		float_t absoluteJudgementTime = std::abs(laneCondition.touchTime - targetNote.arriveLineTime);
		//通常タップ専用
		if (targetNote.type == NoteType::NormalTap) {

			//判定の確定
			bool isConfirmJudgement = false;

			//Perfect用
			if (absoluteJudgementTime < NoteJudgement::Time::PERFECT) {
				//効果音再生
				miniAudio_->Play(tapSeHandle_, false);

				//判定の設定
				record_.perfect++;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Perfect));
				targetNote.judgement = NoteJudgement::Selection::Perfect;
				isConfirmJudgement = true;

				//パーティクルの放出
				if (targetNote.place == NoteLane::Place::Up) {
					perfectParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
				}
				if (targetNote.place == NoteLane::Place::Down) {
					perfectParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
				}

				//パーフェクトのUIを出す
				mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);

				//コンボを増やす
				record_.combo++;
				//スコアを加算
				record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::PERFECT * comboBonusScale_);
			}
			//Great用
			else if (absoluteJudgementTime < NoteJudgement::Time::GREAT) {
				//効果音再生
				miniAudio_->Play(tapSeHandle_, false);

				//判定の設定
				record_.great++;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Great));
				targetNote.judgement = NoteJudgement::Selection::Great;
				isConfirmJudgement = true;

				//パーティクルの放出
				if (targetNote.place == NoteLane::Place::Up) {
					greatParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
				}
				if (targetNote.place == NoteLane::Place::Down) {
					greatParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
				}

				//グレートのUIを出す
				mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);

				//コンボを増やす
				record_.combo++;
				//スコアを加算
				record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::GREAT * comboBonusScale_);
			}
			//Good用
			else if (absoluteJudgementTime < NoteJudgement::Time::GOOD) {
				//効果音再生
				miniAudio_->Play(tapSeHandle_, false);

				//判定の設定
				record_.good++;
				targetNote.judgement = NoteJudgement::Selection::Good;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Good));
				isConfirmJudgement = true;

				//パーティクルの放出
				if (targetNote.place == NoteLane::Place::Up) {
					goodParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
				}
				if (targetNote.place == NoteLane::Place::Down) {
					goodParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
				}

				//グッドのUIを出す
				mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);

				//コンボを増やす
				record_.combo++;
				//スコアを加算
				record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::GOOD * comboBonusScale_);
			}
			//Miss用
			else if (absoluteJudgementTime < NoteJudgement::Time::MISS) {

				//効果音再生
				miniAudio_->Play(missSeHandle_, false);

				//判定の設定
				record_.miss++;
				targetNote.judgement = NoteJudgement::Selection::Miss;
				mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Miss));
				isConfirmJudgement = true;

				//ミスのUIを出す
				mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);

				//コンボを0に戻す
				record_.combo = 0u;
				//スコアの倍率を初期化
				comboBonusScale_ = INITIAL_COMBO_BONUS_SCALE_;
			}

			//判定が確定したらフラグを立てる
			if (isConfirmJudgement) {
				targetNote.isJudged = true;
				//また初期値に戻す
				normalTapNoteArray_[targetNote.poolIndex]->SetIsUsed(false);
				normalTapNoteArray_[targetNote.poolIndex]->SetPoolIndex(-1);
				targetNote.poolIndex = -1;
			}
		}
		else if (targetNote.type == NoteType::HiPassLongStart) {

			//判定の確定
			bool isConfirmJudgement = false;
			if (!targetNote.isLongStartJugged) {
				//Perfect用
				if (absoluteJudgementTime < NoteJudgement::Time::PERFECT) {

					//効果音再生
					miniAudio_->Play(tapSeHandle_, false);

					//判定の設定
					record_.perfect++;
					mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Perfect));
					//コンボを増やす
					record_.combo++;
					targetNote.judgement = NoteJudgement::Selection::Perfect;
					//スコアを加算
					record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::PERFECT * comboBonusScale_);
					//始点を判定済みにする
					targetNote.isLongStartJugged = true;
					//パーティクルの放出
					if (targetNote.place == NoteLane::Place::Up) {
						perfectParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
					}
					if (targetNote.place == NoteLane::Place::Down) {
						perfectParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
					}

					//パーフェクトのUIを出す
					mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);

				}
				//Great用
				else if (absoluteJudgementTime < NoteJudgement::Time::GREAT) {

					//効果音再生
					miniAudio_->Play(tapSeHandle_, false);

					//判定の設定
					record_.great++;
					mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Great));
					//コンボを増やす
					record_.combo++;
					//グレート
					targetNote.judgement = NoteJudgement::Selection::Great;
					//スコアを加算
					record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::GREAT * comboBonusScale_);
					//始点を判定済みにする
					targetNote.isLongStartJugged = true;

					//パーティクルの放出
					if (targetNote.place == NoteLane::Place::Up) {
						greatParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
					}
					if (targetNote.place == NoteLane::Place::Down) {
						greatParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
					}

					//グレートのUIを出す
					mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);
				}
				//Good用
				else if (absoluteJudgementTime < NoteJudgement::Time::GOOD) {

					//効果音再生
					miniAudio_->Play(tapSeHandle_, false);

					//判定の設定
					record_.good++;
					mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Good));
					//コンボを増やす
					record_.combo++;
					//グッド
					targetNote.judgement = NoteJudgement::Selection::Good;
					//スコアを加算
					record_.score += static_cast<uint32_t>(NoteJudgement::BasicScore::GOOD * comboBonusScale_);
					//始点を判定済みにする
					targetNote.isLongStartJugged = true;

					//パーティクルの放出
					if (targetNote.place == NoteLane::Place::Up) {
						goodParticleArray_[static_cast<uint8_t>(NoteLane::Place::Up)]->SetIsRelease();
					}
					if (targetNote.place == NoteLane::Place::Down) {
						goodParticleArray_[static_cast<uint8_t>(NoteLane::Place::Down)]->SetIsRelease();
					}

					//グッドのUIを出す
					mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);
				}
				//Miss用
				else if (absoluteJudgementTime < NoteJudgement::Time::MISS) {
					//効果音再生
					miniAudio_->Play(missSeHandle_, false);

					//判定の設定
					record_.miss++;
					//ミス
					targetNote.judgement = NoteJudgement::Selection::Miss;
					mainScene_->GetGauge()->SetIncreaseValue(static_cast<size_t>(NoteJudgement::Selection::Miss));
					//コンボを0に戻す
					record_.combo = 0u;
					//スコアの倍率を初期化
					comboBonusScale_ = INITIAL_COMBO_BONUS_SCALE_;
					//始点を判定済みにする
					targetNote.isLongStartJugged = true;

					//ミスのUIを出す
					mainScene_->GetJudgementLine()->SetReleaseUI(targetNote.place, targetNote.judgement);
				}
			}


			//ホールド中スコアが増加
			if (laneCondition.isHold &&
				(targetNote.arriveLineTime <= musicTime_ && musicTime_ <= targetNote.endArriveMoveTime_)) {
				laneCondition.isHoldLongNote = true;
				//highPassLongNoteArray_[targetNote.poolIndex]->SetIsUsed(false);
				record_.score += LONG_NOTE_SCORE_INCREASE_VALUE_;
			}
			//比率を計算し、1.0f以上になったら判定済みにする
			float_t endRatio = SingleCalculation::InverseLerp(targetNote.endStartMoveTime_, targetNote.endArriveMoveTime_, musicTime_);
			if (endRatio >= 1.0f) {
				isConfirmJudgement = true;
			}

			//判定が確定したらフラグを立てる
			if (isConfirmJudgement) {
				laneCondition.isHoldLongNote = false;
				targetNote.isJudged = true;
				//また初期値に戻す
				highPassLongNoteArray_[targetNote.poolIndex]->SetIsUsed(false);
				highPassLongNoteArray_[targetNote.poolIndex]->SetPoolIndex(-1);
				targetNote.poolIndex = -1;
			}
		}
	}

#pragma region 各ノーツの更新
	//通常ノーツの設定
	for (uint8_t j = 0u; j < NORMAL_NOTE_AMOUNT_; j++) {
		//使用時
		if (normalTapNoteArray_[j]->GetIsUsed()) {
			//楽曲時間を設定
			normalTapNoteArray_[j]->SetMusicTime(musicTime_);
			//更新
			normalTapNoteArray_[j]->Update();
		}
	}
	//ハイパスロングノーツの設定
	for (uint8_t i = 0u; i < HI_PASS_LONG_NOTE_AMOUNT_; i++) {
		//使用時
		if (highPassLongNoteArray_[i]->GetIsUsed()) {
			//楽曲時間を設定
			highPassLongNoteArray_[i]->SetMusicTime(musicTime_);
			//更新
			highPassLongNoteArray_[i]->Update();
		}
	}

	//ToDo:ハイパスをもとに貼り換え
	//ローパスロングノーツの設定
	for (uint8_t i = 0u; i < LOW_PASS_LONG_NOTE_AMOUNT_; i++) {
		//使用時
		if (lowPassLongNoteArray_[i]->GetIsUsed()) {
			size_t startIndex = 0u;
			for (size_t j = 0u; j < noteInformations.size(); j++) {
				if (noteInformations[j].type == NoteType::LowPassLongStart) {
					startIndex = j;
				}
			}

			for (size_t j = startIndex; j < noteInformations.size(); j++) {
				//現在の比率を計算
				//そこから座標を求めていく
				//終了地点を見つけたら探すのをやめる。
				if (noteInformations[j].type == NoteType::LongEnd) {
					//現在の比率を計算し設定
					float_t currentRatio = SingleCalculation::InverseLerp(noteInformations[j].startMoveTime, noteInformations[j].arriveLineTime, musicTime_);
					currentRatio = std::clamp(currentRatio, 0.0f, 1.0f);
					lowPassLongNoteArray_[i]->SetEndRatio(currentRatio);
					break;
				}
			}
			//楽曲時間を設定
			lowPassLongNoteArray_[i]->SetMusicTime(musicTime_);
			//更新
			lowPassLongNoteArray_[i]->Update();
		}
	}
	//トランスゲート8ノーツの設定
	for (uint8_t i = 0u; i < TRANS_GATE_EIGHTH_LONG_NOTE_AMOUNT_; i++) {
		//使用時
		if (transGateEighthLongNoteArray_[i]->GetIsUsed()) {
			size_t startIndex = 0u;
			for (size_t j = 0u; j < noteInformations.size(); j++) {
				if (noteInformations[j].type == NoteType::TranceGate8LongStart) {
					startIndex = j;
				}
			}

			for (size_t j = startIndex; j < noteInformations.size(); j++) {
				//現在の比率を計算
				//そこから座標を求めていく
				//終了地点を見つけたら探すのをやめる。
				if (noteInformations[j].type == NoteType::LongEnd) {
					//現在の比率を計算し設定
					float_t currentRatio = SingleCalculation::InverseLerp(noteInformations[j].startMoveTime, noteInformations[j].arriveLineTime, musicTime_);
					currentRatio = std::clamp(currentRatio, 0.0f, 1.0f);
					transGateEighthLongNoteArray_[i]->SetEndRatio(currentRatio);
					break;
				}
			}
			//楽曲時間を設定
			transGateEighthLongNoteArray_[i]->SetMusicTime(musicTime_);
			//更新
			transGateEighthLongNoteArray_[i]->Update();
		}
	}
	//トランスゲート16ノーツの設定
	for (uint8_t i = 0u; i < TRANS_GATE_SIXTEENTH_LONG_NOTE_AMOUNT_; i++) {
		//使用時
		if (transGateSixteenthLongNoteArray_[i]->GetIsUsed()) {
			size_t startIndex = 0u;
			for (size_t j = 0u; j < noteInformations.size(); j++) {
				if (noteInformations[j].type == NoteType::TranceGate16LongStart) {
					startIndex = j;
				}
			}

			for (size_t j = startIndex; j < noteInformations.size(); j++) {
				//現在の比率を計算
				//そこから座標を求めていく
				//終了地点を見つけたら探すのをやめる。
				if (noteInformations[j].type == NoteType::LongEnd) {
					//現在の比率を計算し設定
					float_t currentRatio = SingleCalculation::InverseLerp(noteInformations[j].startMoveTime, noteInformations[j].arriveLineTime, musicTime_);
					currentRatio = std::clamp(currentRatio, 0.0f, 1.0f);
					transGateSixteenthLongNoteArray_[i]->SetEndRatio(currentRatio);
					break;
				}
			}
			//楽曲時間を設定
			transGateSixteenthLongNoteArray_[i]->SetMusicTime(musicTime_);
			//更新
			transGateSixteenthLongNoteArray_[i]->Update();
		}
	}

#pragma endregion

}

void PlayMainScene::Pause() {
	//ポーズ中
	if (isPause_) {

		//ポーズ時の選択
		if (input_->IsTriggerKey(DIK_LEFT)) {
			selectedPauseIconIndex_--;
		}
		if (input_->IsTriggerKey(DIK_RIGHT)) {
			selectedPauseIconIndex_++;
		}
		selectedPauseIconIndex_ = std::clamp<int8_t>(selectedPauseIconIndex_, PauseIcon::Restart, PauseIcon::Quit);

		//選択時アイコンが大きくなる
		for (int32_t i = 0; i < PauseIcon::Size; i++) {
			if (i == selectedPauseIconIndex_) {
				pauseSpriteArray_[i]->SetScale({ .x = PAUSE_SELECTED_SCALE_, .y = PAUSE_SELECTED_SCALE_ });
			}
			else {
				pauseSpriteArray_[i]->SetScale({ .x = PAUSE_UNSELECTED_SCALE_, .y = PAUSE_UNSELECTED_SCALE_ });
			}
		}

		if(input_->IsTriggerKey(DIK_RETURN)) {
			if(selectedPauseIconIndex_==PauseIcon::Restart) {
				//カウント開始
				pauseAsset_->SetIsCountDown(true);
			}
			else if(selectedPauseIconIndex_==PauseIcon::Retry) {
				//もう一度最初から
			}
			else if(selectedPauseIconIndex_==PauseIcon::Quit) {
				//終了処理
				miniAudio_->Stop(musicHandle_);
				mainScene_->SetIsQuit();
			}
		}

		//再開処理
		if (pauseAsset_->GetIsEnd()) {
			//音量をもとに戻す
			miniAudio_->ChangeVolume(musicHandle_, 1.0f);
			//再生する
			miniAudio_->Resume(musicHandle_);
			//ポーズ解除
			isPause_ = false;
			//初期状態に戻す
			pauseAsset_->SetIsEnd(false);
		}
		
		//アセットの更新
		pauseAsset_->Update();
	}
	else {
		//ESCAPEかウィンドウの移動中の時
		if (input_->IsTriggerKey(DIK_ESCAPE)) {
			Stop();
		}
		//ウィンドウのタイトルバーに触れた時
		windowsSetup_->SetOnEnterSizeMoveCallback([this]() {
			Stop();
			}
		);
	}
}

void PlayMainScene::Stop() {
	//ESCAPEでポーズ
	miniAudio_->Stop(musicHandle_);
	//止めた時間を記録
	stopTime_ = musicTime_;
	//ポーズ中にする
	isPause_ = true;
}

void PlayMainScene::Touch(LaneCondition& laneCondition, const uint8_t& inputLeft, const uint8_t& inputRight) {

	//トリガー
	if (input_->IsTriggerKey(inputLeft) || input_->IsTriggerKey(inputRight)) {
		laneCondition.isHit = true;
		laneCondition.touchTime = musicTime_;

		//プレイヤー上攻撃
		if (laneCondition.place == NoteLane::Place::Up) {
			mainScene_->GetPlayer2()->SetAttack(laneCondition.place);
		}
		//下攻撃
		else if (laneCondition.place == NoteLane::Place::Down) {
			mainScene_->GetPlayer1()->SetAttack(laneCondition.place);
		}

	}
	else {
		laneCondition.isHit = false;
	}

	//長押し
	if (input_->IsPushKey(inputLeft) || input_->IsPushKey(inputRight)) {
		laneCondition.isHold = true;
	}
	else {
		laneCondition.isHold = false;
	}
}
