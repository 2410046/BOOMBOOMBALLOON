#include "CMeshManager.h"
// メッシュの拡張子
static const std::wstring MESH_X = L".X";

// コンストラクタ
CMeshManager::CMeshManager()
	: m_SkinMapList{}
	, m_StaticMapList{}
{
}

// デストラクタ
CMeshManager::~CMeshManager()
{
	Release();
}

// 解放
void CMeshManager::Release()
{
	m_SkinMapList.clear();
	m_StaticMapList.clear();
}
// スタティックメッシュ取得・生成
CStaticMesh* CMeshManager::GetStatic(
	const std::wstring& name)
{
	// すでに読み込まれているか確認
	auto it = m_StaticMapList.find(name);

	if (it != m_StaticMapList.end())
	{
		return it->second.get();
	}

	// まだ存在しないので生成
	auto mesh = std::make_unique<CStaticMesh>();
	// メッシュの保存先
	static const std::wstring STATIC_MESH_DIR 
		            = L"Data\\Mesh\\Static\\";

	// ファイルパスを作成
	std::wstring fullPath =
		STATIC_MESH_DIR + name + MESH_X;
	// メッシュ読み込み
	if (FAILED(mesh->Init(fullPath.c_str())))
	{
		return nullptr;
	}
	// マップに保存
	CStaticMesh* result = mesh.get();

	m_StaticMapList[name] = std::move(mesh);


	return result;
}
// スキンメッシュ取得・生成
CSkinMesh* CMeshManager::GetSkin(
	const std::wstring& name)
{
	// すでに読み込まれているか確認
	auto it = m_SkinMapList.find(name);

	if (it != m_SkinMapList.end())
	{
		return it->second.get();
	}


	// まだ存在しないので生成
	auto mesh = std::make_unique<CSkinMesh>();

	// メッシュの保存先
	static const std::wstring SKIN_MESH_DIR 
		              = L"Data\\Mesh\\Skin\\";
	// ファイルパス作成
	std::wstring fullPath =
		SKIN_MESH_DIR + name + MESH_X;


	// メッシュ読み込み
	if (FAILED(mesh->Init(fullPath.c_str())))
	{
		return nullptr;
	}


	// マップに保存
	CSkinMesh* result = mesh.get();

	m_SkinMapList[name] = std::move(mesh);


	return result;
}