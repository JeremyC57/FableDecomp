// Test for the row at 0x0054A4F0: CUserProfileManager::GetMusicVolume() const on the shared header class (HP3 header port), driven on a
// zeroed 0x140-byte profile image (the retail sizeof) with UseNewProfileValues (+0x0C) clear and set.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#include "fable_user_profile.h"
int main()
{
    static unsigned char image[0x140];
    std::memset(image, 0, sizeof(image));
    *(float*)(image + 0x28) = 1.5f;
    *(float*)(image + 0xe8) = 9.25f;
    const CUserProfileManager* profile = (const CUserProfileManager*)image;
    float r0 = profile->GetMusicVolume();
    image[0x0c] = 1;
    float r1 = profile->GetMusicVolume();
    if (r0 == 1.5f && r1 == 9.25f) {
        printf("0054a4f0_TEST PASS\n");
        return 0;
    }
    printf("FAIL r0=%f r1=%f\n", r0, r1);
    return 1;
}
