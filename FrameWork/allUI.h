#pragma once

#include "Include.h"

extern int g_MouseX;
extern int g_MouseY;
extern bool g_MouseDown;

enum SliderType {
    SLIDER_BGM,
    SLIDER_SE
};

class Slider
{
public:
    Sprite bar;       // 슬라이더 바 이미지
    Sprite handle;    // 슬라이더 핸들 이미지

    int x, y;         // 바 시작 위치
    int width;        // 슬라이더 바 길이
    int volume;       // 0~100
    bool isDragging;
    bool showSliderMenu = false;
    SliderType type;

    void Init(SliderType t, int posX, int posY);
    void Update(int mouseX, int mouseY, bool mouseDown);
    void Draw();
    bool IsInHandle(int mouseX, int mouseY);
    void ApplyVolume();  // 슬라이더 타입에 따라 볼륨 적용
};

extern Slider sliderBGM;
extern Slider sliderSE;
//extern Slider slider;