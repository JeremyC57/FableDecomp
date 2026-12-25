// behaviour test for 0x00466426: NSpeechGainManager::CDialogueLayerDef::GetSizeofClass gives 0x40, the packed base of 0x25 bytes, three bytes of alignment and six floats
// The class is a model that is never constructed (no class table).
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>

namespace NSpeechGainManager {
class CDialogueLayerDef { public:
    unsigned char base[0x25];
    float ResponseTimeSecsAttack, ResponseTimeSecsRelease, GainLevelHigh, GainLevelMid, GainLevelLow, FocusShiftDistanceThreshold;
    unsigned long GetSizeofClass() { return sizeof(*this); }
};
}
static float g_object[16];

int main()
{
    unsigned long r = ((NSpeechGainManager::CDialogueLayerDef*)(g_object))->GetSizeofClass();
    if (r != 0x40u) {
        std::printf("00466426_TEST FAIL got %lu\n", r);
        return 1;
    }
    std::printf("PASS_00466426\n");
    return 0;
}
