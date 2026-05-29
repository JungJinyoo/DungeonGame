#include "Include.h"

Sound sound;

Sound::Sound(void)
{
    bgmVolume = 100; // 기본값: 최대 볼륨
    seVolume = 100;
}

Sound::~Sound(void)
{
}

void Sound::Init()
{
    g_pSoundManager->Create(&m_Bk1, (LPWSTR)L"./resource/Sound/BGM_0001.wav", DSBCAPS_CTRLVOLUME, GUID_NULL);
    g_pSoundManager->Create(&m_Shot, (LPWSTR)L"./resource/Sound/Hit_Hurt10.wav", DSBCAPS_CTRLVOLUME, GUID_NULL);

    SetBGMVolume(bgmVolume);
    SetSEVolume(seVolume);
}

void Sound::SetBGMVolume(int volume)
{
    bgmVolume = max(0, min(100, volume)); // 0~100 제한

    int dsVolume = DSBVOLUME_MIN + (int)((DSBVOLUME_MAX - DSBVOLUME_MIN) * (bgmVolume / 100.0f));


    if (m_Bk1)
    {
        m_Bk1->GetBuffer(0)->SetVolume(dsVolume);
    }
}

void Sound::SetSEVolume(int volume)
{
    seVolume = max(0, min(100, volume));
    int dsVolume = DSBVOLUME_MIN + (int)((DSBVOLUME_MAX - DSBVOLUME_MIN) * (seVolume / 100.0f));

    char dbg[64];
    sprintf_s(dbg, "SE Volume: %d → DS: %d", seVolume, dsVolume);
    OutputDebugStringA(dbg); // 디버그 출력창에 출력

    if (m_Shot)
    {
        LPDIRECTSOUNDBUFFER buf = m_Shot->GetBuffer(0);
        if (buf)
        {
            buf->SetVolume(dsVolume);
        }
        else
        {
            MessageBoxA(NULL, "SE GetBuffer(0) == NULL", "Error", MB_OK);//디버깅용
        }
    }
    else
    {
        MessageBoxA(NULL, "m_Shot is NULL", "Error", MB_OK);//디버깅용
    }
}


