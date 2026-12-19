#include <stdio.h>
// Behaviour of CTCWife::IsInLoveWithHero (0x006CF900): courting the hero and OpinionAttitude == OPINION_ATTITUDE_TYPE_LOVE (12).
enum EOpinionAttitudeType { OPINION_ATTITUDE_TYPE_LOVE = 12 };
static bool g_courting = true;
class CTCWife { public:
    char pad0[0x10];
    EOpinionAttitudeType OpinionAttitude;
    bool IsCourtingHero() const { return g_courting; }
    bool IsInLoveWithHero() const { return IsCourtingHero() && OpinionAttitude == OPINION_ATTITUDE_TYPE_LOVE; }
};
int main()
{
    CTCWife w;
    w.OpinionAttitude = OPINION_ATTITUDE_TYPE_LOVE; g_courting = true;  bool r1 = w.IsInLoveWithHero();
    w.OpinionAttitude = OPINION_ATTITUDE_TYPE_LOVE; g_courting = false; bool r2 = w.IsInLoveWithHero();
    w.OpinionAttitude = (EOpinionAttitudeType)5;    g_courting = true;  bool r3 = w.IsInLoveWithHero();
    if (r1 && !r2 && !r3) { printf("WIFE_LOVE_OK\n"); return 0; }
    printf("WIFE_LOVE_FAIL\n");
    return 1;
}
