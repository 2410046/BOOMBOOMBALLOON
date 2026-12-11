//
//#pragma once
//
//#include <d3d11.h>
//#include <wincodec.h>
//#include <wrl/client.h>
//#include <vector>
//
//#include "Asset/Sprite/Sprite2D/CSprite2D.h"
//
////using Microsoft::WRL::ComPtr;
//
//class CGifObject
//{
//private:
//
//    //// GIFのフレーム情報
//    //struct FrameData
//    //{
//    //    ComPtr<ID3D11ShaderResourceView> Texture;
//
//    //    // フレームの表示時間
//    //    float Time;
//    //};
//
//    // フレーム一覧
//    std::vector<FrameData> m_Frames;
//
//    // 現在のフレーム
//    size_t m_Frame;
//
//    // 経過時間
//    float m_Timer;
//
//public:
//
//    CGifObject();
//
//    // GIF読み込み
//    bool Load(
//        const wchar_t* pFileName,
//        CSprite2D& sprite
//    );
//
//    // 更新
//    void Update(
//        float deltaTime,
//        CSprite2D& sprite
//    );
//
//    // 解放
//    void Release();
//
//    // フレーム数取得
//    size_t GetFrameCount() const
//    {
//        return m_Frames.size();
//    }
//};