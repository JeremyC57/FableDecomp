// Behaviour test for 0x0088EDA0 CGameScriptInterface::CameraUseScreenEffect: an empty hook (`ret 0Ch`) that reads none of its three
// float arguments and touches nothing.
#include <stdio.h>

void __stdcall CGameScriptInterface_CameraUseScreenEffect(float effectIntensity, float fadeInDuration, float fadeOutDuration)
{
    (void)effectIntensity;
    (void)fadeInDuration;
    (void)fadeOutDuration;
}

int main()
{
    int marker = 12345;
    CGameScriptInterface_CameraUseScreenEffect(1.0f, 2.0f, 3.0f);
    CGameScriptInterface_CameraUseScreenEffect(0.0f, 0.0f, 0.0f);
    if (marker != 12345) { printf("CAMERA_USE_SCREEN_EFFECT_TEST FAIL\n"); return 1; }
    printf("CAMERA_USE_SCREEN_EFFECT_TEST PASS\n");
    return 0;
}
