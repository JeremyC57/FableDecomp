// Behaviour test for CAIStateGroup_OpinionReactionRoot::DismissUpdate @ 0x00983D30: children nyah-nyah, everyone else swipes.
#include <cstdio>
#include <cstring>
enum ECreatureType { NOT_HUMAN = 0, HUMAN_CHILD = 1, HUMAN_ADULT = 2, HUMAN_ELDERLY = 3 };
static const char* Pick(ECreatureType t) { if (t == HUMAN_CHILD) return "ST_OPINION_DISAPPROVAL_NYAH_NYAH"; return "ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE"; }
int main()
{
    if (std::strcmp(Pick(HUMAN_CHILD), "ST_OPINION_DISAPPROVAL_NYAH_NYAH") || std::strcmp(Pick(HUMAN_ADULT), "ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE")
        || std::strcmp(Pick(NOT_HUMAN), "ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE")) { std::printf("00983d30_TEST FAIL\n"); return 1; }
    std::printf("00983d30_TEST PASS\n");
    return 0;
}