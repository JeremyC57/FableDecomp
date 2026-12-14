// Behaviour test for 0x0088EDB0 CGameScriptInterface::CameraCancelScreenEffect: an empty hook (`ret`) that touches nothing.
#include <stdio.h>

void __fastcall CGameScriptInterface_CameraCancelScreenEffect(void* self)
{
    (void)self;
}

int main()
{
    int marker = 12345;
    CGameScriptInterface_CameraCancelScreenEffect(&marker);
    if (marker != 12345) { printf("CAMERA_CANCEL_SCREEN_EFFECT_TEST FAIL\n"); return 1; }
    printf("CAMERA_CANCEL_SCREEN_EFFECT_TEST PASS\n");
    return 0;
}
