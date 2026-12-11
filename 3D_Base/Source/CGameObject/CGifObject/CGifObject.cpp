//#include "CDirectX11.h"
//#include"CGifObject.h"
//#include <propvarutil.h>
//
//// コンストラクタ
//CGifObject::CGifObject()
//    : m_Frame(0)
//    , m_Timer(0.0f)
//{
//}
//
//// GIF読み込み
//bool CGifObject::Load(
//    const wchar_t* pFileName,
//    CSprite2D& sprite)
//{
//    //Release();
//
//    //// デバイス取得
//    //ID3D11Device* pDevice = CDirectX11::GetDevice();
//
//    //if (pDevice == nullptr)
//    //{
//    //    return false;
//    //}
//
//    //// WICファクトリー作成
//    //ComPtr<IWICImagingFactory> pFactory;
//
//    //HRESULT hr = CoCreateInstance(
//    //    CLSID_WICImagingFactory,
//    //    nullptr,
//    //    CLSCTX_INPROC_SERVER,
//    //    IID_PPV_ARGS(&pFactory)
//    //);
//
//    //if (FAILED(hr))
//    //{
//    //    return false;
//    //}
//
//    //// GIFデコーダー作成
//    //ComPtr<IWICBitmapDecoder> pDecoder;
//
//    //hr = pFactory->CreateDecoderFromFilename(
//    //    pFileName,
//    //    nullptr,
//    //    GENERIC_READ,
//    //    WICDecodeMetadataCacheOnLoad,
//    //    &pDecoder
//    //);
//
//    //if (FAILED(hr))
//    //{
//    //    return false;
//    //}
//
//    //// フレーム数取得
//    //UINT frameCount = 0;
//
//    //hr = pDecoder->GetFrameCount(&frameCount);
//
//    //if (FAILED(hr) || frameCount == 0)
//    //{
//    //    return false;
//    //}
//
//    //// フレームを順番に読み込む
//    //for (UINT i = 0; i < frameCount; i++)
//    //{
//    //    ComPtr<IWICBitmapFrameDecode> pFrame;
//
//    //    hr = pDecoder->GetFrame(i, &pFrame);
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    // --------------------------------
//    //    // フレーム表示時間取得
//    //    // --------------------------------
//    //    float frameTime = 0.1f;
//
//    //    ComPtr<IWICMetadataQueryReader> pMetadata;
//
//    //    hr = pFrame->GetMetadataQueryReader(&pMetadata);
//
//    //    if (SUCCEEDED(hr))
//    //    {
//    //        PROPVARIANT value;
//    //        PropVariantInit(&value);
//
//    //        hr = pMetadata->GetMetadataByName(
//    //            L"/grctlext/Delay",
//    //            &value
//    //        );
//
//    //        if (SUCCEEDED(hr))
//    //        {
//    //            UINT delay = 0;
//
//    //            if (SUCCEEDED(PropVariantToUInt32(
//    //                value, &delay)))
//    //            {
//    //                frameTime = delay * 0.01f;
//    //            }
//    //        }
//
//    //        PropVariantClear(&value);
//    //    }
//
//    //    if (frameTime <= 0.0f)
//    //    {
//    //        frameTime = 0.1f;
//    //    }
//
//    //    // --------------------------------
//    //    // 画像サイズ取得
//    //    // --------------------------------
//    //    UINT width = 0;
//    //    UINT height = 0;
//
//    //    hr = pFrame->GetSize(&width, &height);
//
//    //    if (FAILED(hr) || width == 0 || height == 0)
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    // --------------------------------
//    //    // ピクセル形式変換
//    //    // --------------------------------
//    //    ComPtr<IWICFormatConverter> pConverter;
//
//    //    hr = pFactory->CreateFormatConverter(
//    //        &pConverter
//    //    );
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    hr = pConverter->Initialize(
//    //        pFrame.Get(),
//    //        GUID_WICPixelFormat32bppBGRA,
//    //        WICBitmapDitherTypeNone,
//    //        nullptr,
//    //        0.0,
//    //        WICBitmapPaletteTypeCustom
//    //    );
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    // --------------------------------
//    //    // ピクセルデータ取得
//    //    // --------------------------------
//    //    UINT stride = width * 4;
//    //    UINT bufferSize = stride * height;
//
//    //    std::vector<BYTE> pixels(bufferSize);
//
//    //    hr = pConverter->CopyPixels(
//    //        nullptr,
//    //        stride,
//    //        bufferSize,
//    //        pixels.data()
//    //    );
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    // --------------------------------
//    //    // DirectX11テクスチャ作成
//    //    // --------------------------------
//    //    D3D11_TEXTURE2D_DESC desc = {};
//
//    //    desc.Width = width;
//    //    desc.Height = height;
//    //    desc.MipLevels = 1;
//    //    desc.ArraySize = 1;
//    //    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
//    //    desc.SampleDesc.Count = 1;
//    //    desc.Usage = D3D11_USAGE_DEFAULT;
//    //    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
//
//    //    D3D11_SUBRESOURCE_DATA data = {};
//
//    //    data.pSysMem = pixels.data();
//    //    data.SysMemPitch = stride;
//
//    //    ComPtr<ID3D11Texture2D> pTexture;
//
//    //    hr = pDevice->CreateTexture2D(
//    //        &desc,
//    //        &data,
//    //        &pTexture
//    //    );
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    // --------------------------------
//    //    // シェーダーリソースビュー作成
//    //    // --------------------------------
//    //    FrameData frame = {};
//
//    //    hr = pDevice->CreateShaderResourceView(
//    //        pTexture.Get(),
//    //        nullptr,
//    //        &frame.Texture
//    //    );
//
//    //    if (FAILED(hr))
//    //    {
//    //        Release();
//    //        return false;
//    //    }
//
//    //    frame.Time = frameTime;
//
//    //    m_Frames.push_back(frame);
//    //}
//
//    //// 最初のフレームを設定
//    //m_Frame = 0;
//    //m_Timer = 0.0f;
//
//    //sprite.SetTexture(
//    //    m_Frames[0].Texture.Get()
//    //);
//
//    //return true;
//}
//
//// 更新
//void CGifObject::Update(
//    float deltaTime,
//    CSprite2D& sprite)
//{
//    //if (m_Frames.empty())
//    //{
//    //    return;
//    //}
//
//    //m_Timer += deltaTime;
//
//    //// フレーム切り替え
//    //while (m_Timer >= m_Frames[m_Frame].Time)
//    //{
//    //    m_Timer -= m_Frames[m_Frame].Time;
//
//    //    m_Frame++;
//
//    //    // 最後まで再生したら最初に戻す
//    //    if (m_Frame >= m_Frames.size())
//    //    {
//    //        m_Frame = 0;
//    //    }
//
//    //    // スプライトのテクスチャ変更
//    //    sprite.SetTexture(
//    //        m_Frames[m_Frame].Texture.Get()
//    //    );
//    //}
//}
//
//// 解放
//void CGifObject::Release()
//{
//    m_Frames.clear();
//
//    m_Frame = 0;
//    m_Timer = 0.0f;
//}