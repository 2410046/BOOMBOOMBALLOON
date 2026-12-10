#include "CCharacter.h"
CCharacter::CCharacter()
	: m_pCollider   ( nullptr )
	, m_Speed	    ( 0.1f )
	, m_Scale       ( 0.f )
	, m_time		( 0.f )
	, m_angle		( -1.59f )

{
	//クオータニオンの初期化
	InitQuotanion();
}

CCharacter::~CCharacter()
{
}

void CCharacter::Update()
{
	m_vPosition.y = 1.f;
	CStaticMeshObject::Update();
}

void CCharacter::Draw(const CCamera*pCamera)
{
	CStaticMeshObject::Draw(pCamera);
}
//オブジェクトを上下させる
void CCharacter::UpDown(float& pos)
{
	constexpr float Speed = 0.05f;
	constexpr float rate = 0.3f;
	// 時間を進める
	m_time += Speed;
	// 上下にふわふわ動く
	pos = 1.f + (float)(sin(m_time) * rate);
}
//回転
bool CCharacter::TurnUpdate(float Speed,float Max,bool Loop)
{
	m_angle += Speed;

	if (m_angle >= Max)
	{
		if (!Loop)
		{
			m_angle = Max;
		}
	}

	D3DXQuaternionRotationYawPitchRoll(
		&m_vQuaternion,
		m_angle,
		0.f,
		0.f);

	return (m_angle >= Max);
}
//クオータニオンの初期化
void CCharacter::InitQuotanion(float Angle)
{
	D3DXQUATERNION quaternion;

	D3DXQuaternionRotationYawPitchRoll(
		&quaternion,
		D3DX_PI / Angle,  // 左90度３．ｆ-wotoru
		0.0f,
		0.0f);

	m_vQuaternion = quaternion;
}

//クオータニオン対応
void CCharacter::Quotanion(D3DXVECTOR3 moveDir)
{
	D3DXVec3Normalize(&moveDir, &moveDir);

	// ===== 回転（クォータニオン）=====
	float yaw = atan2f(moveDir.x, moveDir.z) - D3DX_PI / 2;

	D3DXQUATERNION targetRot;
	D3DXQuaternionRotationYawPitchRoll(
		&targetRot,
		yaw,
		0.0f,
		0.0f
	);

	// スムーズ回転
	D3DXQuaternionSlerp(
		&m_vQuaternion,
		&m_vQuaternion,
		&targetRot,
		0.2f
	);
}