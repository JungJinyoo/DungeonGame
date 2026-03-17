#pragma once

class Sound
{
public:
    Sound(void);
    ~Sound(void);

    CSoundManager* g_pSoundManager;
    CSound* m_Bk1;     // 배경음
    CSound* m_Shot;    // 공격 효과음

    int m_Select;

    int bgmVolume;     // 배경음 볼륨 (0~100)
    int seVolume;      // 효과음 볼륨 (0~100)

    void Init();
    void SetBGMVolume(int volume);  // 볼륨 0~100
    void SetSEVolume(int volume);   // 볼륨 0~100
};

extern Sound sound;