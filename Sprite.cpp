#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Sprite.h"
#include <DirectXColors.h>
#include <WICTextureLoader.h>
#include <exception>
#include <utility>

using namespace DirectX;

bool Sprite::Initialize(ID3D11Device* device, ID3D11DeviceContext* context,
    const std::filesystem::path& fontPath,
    const std::array<std::filesystem::path, 3>& hpIconPaths)
{
    Sprite loaded;
    for (size_t i = 0; i < hpIconPaths.size(); ++i) {
        if (FAILED(CreateWICTextureFromFile(device, hpIconPaths[i].c_str(), nullptr,
            loaded.hpIcons_[i].GetAddressOf()))) {
            OutputDebugStringW(hpIconPaths[i].c_str());
            return false;
        }
    }
    try {
        loaded.batch_ = std::make_unique<SpriteBatch>(context);
        loaded.font_ = std::make_unique<SpriteFont>(device, fontPath.c_str());
        loaded.states_ = std::make_unique<CommonStates>(device);
    }
    catch (const std::exception& error) {
        OutputDebugStringA(error.what());
        return false;
    }
    *this = std::move(loaded);
    return true;
}

void Sprite::Begin()
{
    batch_->Begin(SpriteSortMode_Deferred, states_->NonPremultiplied());
}

void Sprite::End()
{
    batch_->End();
}

void Sprite::DrawString(const wchar_t* text, const XMFLOAT2& position, FXMVECTOR color)
{
    font_->DrawString(batch_.get(), text, position, color);
}

void Sprite::DrawTextCenter(const wchar_t* text, float screenWidth, float screenHeight, FXMVECTOR color)
{
    XMFLOAT2 origin;
    XMStoreFloat2(&origin, XMVectorScale(font_->MeasureString(text), 0.5f));
    font_->DrawString(batch_.get(), text, XMFLOAT2(screenWidth * 0.5f, screenHeight * 0.5f),
        color, 0.0f, origin);
}

void Sprite::DrawHpIcon(HpIcon icon, const XMFLOAT2& position, float scale)
{
    batch_->Draw(hpIcons_[static_cast<size_t>(icon)].Get(), position, nullptr,
        Colors::White, 0.0f, XMFLOAT2(0, 0), scale);
}
