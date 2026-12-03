#include "Transition.h"
#include <Windows/WindowsSetup.h>
#include <TextureManager.h>
#include <Easing.h>


void Transition::Initialize(){
	//テクスチャの読み込み
	textureHandle_ = Elysia::TextureManager::GetInstance()->Load("Resources/Sprite/Back/White.png");

	//テクスチャの縦幅を取得
	uint16_t textureHeight = static_cast<uint16_t>(Elysia::TextureManager::GetInstance()->GetTextureSize(textureHandle_).y);
	heightScale_ = 1.0f / static_cast<float_t>(DIVIDE_NUMBER_)+0.01f;
	//スプライトの生成
	for (uint8_t i = 0u;i < DIVIDE_NUMBER_;i++) {
		spriteArray_[i] = Elysia::Sprite::Create(textureHandle_);
		spriteArray_[i]->SetScale({ .x = widthScale_, .y = heightScale_ });
		//偶数列の時は右から
		float_t anchorPointX = 1.0f;
		float_t positionX = 0.0f;
		if (i % 2u == 0u) {
			anchorPointX = 1.0f;
			positionX = static_cast<float_t>(Elysia::WindowsSetup::GetInstance()->GetClientSize().x);
		}
		else {
			anchorPointX = 0.0f;
			positionX = 0;
		}
		spriteArray_[i]->SetAnchorPoint({ .x = anchorPointX, .y = 0.0f });
		spriteArray_[i]->SetPosition({ .x = positionX, .y = static_cast<float_t>(i * textureHeight / DIVIDE_NUMBER_) });
	}

	//フェード
	whiteFade_ = Elysia::Sprite::Create(textureHandle_);
	whiteFade_->SetTransparency(transparency_);

}

void Transition::Update(){

	for (uint8_t i = 0u;i < DIVIDE_NUMBER_;i++) {
		spriteArray_[i]->SetScale({ .x = widthScale_, .y = heightScale_ });
	}

	//フェードの透明度
	whiteFade_->SetTransparency(transparency_);

#ifdef _DEBUG
	ImGui::Begin("トランジション");
	ImGui::SliderFloat("幅スケール", &widthScale_, 0.0f, 1.0f);
	ImGui::InputFloat("フェードの透明度", &transparency_);
	ImGui::End();
#endif // _DEBUG


}

void Transition::DrawSprite(){
	for (uint8_t i = 0u;i < DIVIDE_NUMBER_;i++) {
		spriteArray_[i]->Draw();
	}

	//フェード(白)
	whiteFade_->Draw();
}

void Transition::ShortlyOpen(){
	//閉じている状態の時に開く
	if (!isOpened_ && isClosed_) {
		isOpened_ = true;
		isClosed_ = false;

		sideT_ = 1.0f;
		widthScale_ = 0.0f;
	}
}

bool Transition::SetOpenTransition(){

	bool isEnd = false;

	//閉じている状態の時に開く
	if (!isOpened_&& isClosed_) {
		
		//イージングで滑らかに開ける
		sideT_ += DELTA_TIME_;
		sideT_ = std::clamp(sideT_, 0.0f, 1.0f);
		//最大値になったら開いた状態にする
		if (sideT_ >= 1.0f) {
			isOpened_ = true;
			isClosed_ = false;
			sideT_ = 1.0f;
			isEnd = true;
		}
		
		widthScale_ = 1.0f - Easing::EaseInOutQuad(sideT_);
		

	}
	return isEnd;
}

bool Transition::SetCloseTransition(){
	bool isEnd = false;

	//閉じている状態の時に開く
	if (!isClosed_&&isOpened_) {

		//イージングで滑らかに開ける
		sideT_ -= DELTA_TIME_;
		sideT_ = std::clamp(sideT_, 0.0f, 1.0f);
		//最大値になったら開いた状態にする
		if (sideT_ <= 0.0f) {
			isOpened_ = false;
			isClosed_ = true;
			sideT_ = 0.0f;
			isEnd = true;
		}
		
		widthScale_ = 1.0f-Easing::EaseInOutQuad(sideT_);
	}
	return isEnd;
}

bool Transition::SetWhiteFadeIn(){
	bool isEnd = false;

	//閉じている状態の時に開く
	if (!isClosed_ && isOpened_) {

		//イージングで滑らかに開ける
		transparencyT_ += DELTA_TIME_;
		transparencyT_ = std::clamp(transparencyT_, 0.0f, 1.0f);
		//最大値になったら開いた状態にする
		if (transparencyT_ >= 1.0f) {
			isOpened_ = false;
			isClosed_ = true;
			transparencyT_ = 1.0f;
			isEnd = true;
		}
		//透明度の設定
		transparency_ = transparencyT_;

	}
	return isEnd;
}

bool Transition::SetWhiteFadeOut(){
	bool isEnd = false;

	//閉じている状態の時に開く
	if (!isOpened_ && isClosed_) {
		//イージングで滑らかに開ける
		transparencyT_ -= DELTA_TIME_;
		transparencyT_ = std::clamp(transparencyT_, 0.0f, 1.0f);
		//最大値になったら開いた状態にする
		if (transparencyT_ <= 0.0f) {
			isOpened_ = true;
			isClosed_ = false;
			transparencyT_ = 0.0f;
			isEnd = true;
		}
		//透明度の設定
		transparency_ = transparencyT_;
	}
	return isEnd;
}
