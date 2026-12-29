// Links the row object: CTCTargetingPlayer::StatRegisterClass sets the first switch and clears the second.
#include <stdio.h>
#include <string.h>
class CTCTargetingPlayer {
public:
    static void __fastcall StatRegisterClass();
    static bool A() { return PlayerTargetingLineOfSightTest; }
    static bool B() { return PlayerTargetingBuildingVolumeTest; }
private:
    static bool PlayerTargetingLineOfSightTest, PlayerTargetingBuildingVolumeTest;
};
bool CTCTargetingPlayer::PlayerTargetingLineOfSightTest = false;
bool CTCTargetingPlayer::PlayerTargetingBuildingVolumeTest = true;
#define CHECK(x) if (!(x)) { printf("00802370_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CHECK(!CTCTargetingPlayer::A() && CTCTargetingPlayer::B())
    CTCTargetingPlayer::StatRegisterClass();
    CHECK(CTCTargetingPlayer::A() && !CTCTargetingPlayer::B())
    printf("00802370_TEST PASS\n");
    return 0;
}
