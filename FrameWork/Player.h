#pragma once
#include "Include.h"

struct Effect
{
	int x, y;             // 화면 상 좌표
	int frame = 0;        // 애니메이션 프레임
	ULONGLONG startTime;  // 이펙트 시작 시간
	bool active = false;  // 이펙트 활성화 여부
};
class Player
{
	float gravity;
	bool grounded;
	Move move;
	Effect attackEffect;
public:
	Player();
	~Player();
	Stat stat;
	Sprite playerimg[20];
	Sprite Effects[3];

	D3DXIMAGE_INFO imagesinfo;
	RECT m_rc;
	D3DXVECTOR2 pos;

	DWORD m_PlayerTime;
	DWORD RecoverTime = 0;
	DWORD Invincible;
	ULONGLONG jumpStartTime = 0;

	int P_PosX;
	int P_PosY;
	int setPY, setPX;
	float jumpOffsetY = 0.0f; // 실제 출력 y좌표 보정용

	bool Canattack();
	bool isJumping = false;

	void UseAp(int U);
	void Init();
	void Update();
	void Draw();
	void Player::Damaged(double D);
	void ChangeMap(unsigned int newMap[15][40], int startX, int startY);
	void SetCameraToPlayer();

	void AttackTry(int A);
	int x, y;
	int M_num = 0;
	int M_YCamtarget = 0;
	int M_YCamcurrent = 0;
	int M_XCamtarget = 0;
	int M_XCamcurrent = 0;
	int loadspeed = 0;
};

extern Player player;
extern int stage;
