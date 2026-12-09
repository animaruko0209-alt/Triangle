#pragma once

#include <array>
#include <filesystem>
#include <memory>
#include <wrl/client.h>
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include <CommonStates.h>

class Sprite
{
public:
    enum class HpIcon { Green, Yellow, Red };

    bool Initialize(ID3D11Device* device, ID3D11DeviceContext* context,
        const std::filesystem::path& fontPath,
        const std::array<std::filesystem::path, 3>& hpIconPaths);
    void Begin();
    void End();
    void DrawString(const wchar_t* text, const DirectX::XMFLOAT2& position,
        DirectX::FXMVECTOR color);
    void DrawTextCenter(const wchar_t* text, float screenWidth, float screenHeight,
        DirectX::FXMVECTOR color);
    void DrawHpIcon(HpIcon icon, const DirectX::XMFLOAT2& position, float scale);

private:
    std::unique_ptr<DirectX::SpriteBatch> batch_;
    std::unique_ptr<DirectX::SpriteFont> font_;
    std::unique_ptr<DirectX::CommonStates> states_;
    std::array<Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>, 3> hpIcons_;
};
