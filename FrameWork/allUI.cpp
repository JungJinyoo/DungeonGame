#include "Include.h"
//Slider slider;

Slider sliderBGM;
Slider sliderSE;

int g_MouseX;
int g_MouseY;
bool g_MouseDown;

void Slider::Init(SliderType t, int posX, int posY)
{

    type = t;
    x = posX;
    y = posY;
    width = 200;
    volume = 100;
    isDragging = false;
    char FileName[256];

    sprintf_s(FileName, "./resource/Img/bgmbar.png");
    bar.Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

    sprintf_s(FileName, "./resource/Img/bgmhandle.png");
    handle.Create(FileName, false, D3DCOLOR_XRGB(0, 0, 0));

}

void Slider::ApplyVolume()
{
    if (type == SLIDER_BGM)
        sound.SetBGMVolume(volume);
    else if (type == SLIDER_SE)
        sound.SetSEVolume(volume);
}

bool Slider::IsInHandle(int mouseX, int mouseY)
{
    int handleX = x + volume * width / 100;
    return (mouseX >= handleX - 10 && mouseX <= handleX + 10 &&
        mouseY >= y - 10 && mouseY <= y + 20);
}

void Slider::Update(int mouseX, int mouseY, bool mouseDown)
{
    if (!showSliderMenu) return;

    if (mouseDown)
    {
        if (!isDragging && IsInHandle(mouseX, mouseY))
            isDragging = true;

        if (isDragging)
        {
            int newVolume = (mouseX - x) * 100 / width;
            if (newVolume < 0) newVolume = 0;
            if (newVolume > 100) newVolume = 100;
            volume = newVolume;
            ApplyVolume();  // 실시간 반영
        }
    }
    else
    {
        isDragging = false;
    }
    
}

void Slider::Draw()
{
    if (showSliderMenu)
    {
        

        bar.Draw(x, y);
        int handleX = x + volume * width / 100;
        handle.Draw(handleX, y - 5);

        char buf[32];
        if (type == SLIDER_BGM)
            sprintf_s(buf, "BGM Volume: %d", volume);
        else if (type == SLIDER_SE)
            sprintf_s(buf, "SE Volume: %d", volume);

        dv_font.DrawString(buf, x, y - 25, D3DCOLOR_XRGB(255, 255, 255));
    }
}