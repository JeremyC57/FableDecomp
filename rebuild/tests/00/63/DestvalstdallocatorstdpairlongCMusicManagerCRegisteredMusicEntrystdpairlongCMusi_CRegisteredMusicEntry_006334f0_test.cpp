// Behaviour test (classes renamed *Model) for CPlayer::UninitModeClickPastText (0x006334f0): portable model of the row (engine/CPlayer.h InputProcessClickPastText +0x140 and
// InputProcessCutScene +0x1a4, both taken off the interface in member order; the mode arguments are unused).
#include <cstdio>

class CAInputProcessModel { public: int pad; void RemoveFromInterface(); };
typedef long EPlayerMode;
class CProcessedInput;

class CPlayerModel { public:
    char pad[0x140];
    CAInputProcessModel* InputProcessClickPastText;   // +0x140
    char pad2[0x1a4 - 0x140 - 4];
    CAInputProcessModel* InputProcessCutScene;        // +0x1a4
    void UninitModeClickPastText(EPlayerMode mode, CProcessedInput* input);
};

static int g_calls = 0;
static CAInputProcessModel* g_seen[4];

void CAInputProcessModel::RemoveFromInterface()
{
    if (g_calls < 4) g_seen[g_calls] = this;
    g_calls++;
}

void CPlayerModel::UninitModeClickPastText(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessClickPastText->RemoveFromInterface();
    InputProcessCutScene->RemoveFromInterface();
}

int main()
{
    CPlayerModel p;
    CAInputProcessModel a, b;
    p.InputProcessClickPastText = &a;
    p.InputProcessCutScene = &b;
    g_calls = 0;
    p.UninitModeClickPastText(3, (CProcessedInput*)0);
    if (g_calls == 2 && g_seen[0] == &a && g_seen[1] == &b) {
        printf("DEST_VAL_OK\n");
        return 0;
    }
    printf("FAIL calls=%d\n", g_calls);
    return 1;
}
