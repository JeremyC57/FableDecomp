// Behaviour test for 0x00415FD3 CMainGameComponent::ConvertWFToSeconds(float): world frames / ConstantFPS (registered PassPattern kept).
#include <stdio.h>

class CMainGameComponent {
public:
    static long ConstantFPS;
    static long __fastcall GetConstantFPS() { return ConstantFPS; }
    static float __fastcall ConvertWFToSeconds(float wf) { return wf / GetConstantFPS(); }
};
long CMainGameComponent::ConstantFPS = 4;

int main(void)
{
    CMainGameComponent::ConstantFPS = 4;
    float r = CMainGameComponent::ConvertWFToSeconds(10.0f);
    if (r == 2.5f) {
        CMainGameComponent::ConstantFPS = 2;
        float r2 = CMainGameComponent::ConvertWFToSeconds(9.0f);
        if (r2 == 4.5f) {
            printf("OK_0x00415fd3 ");
            return 0;
        }
    }
    printf("FAIL ");
    return 1;
}
