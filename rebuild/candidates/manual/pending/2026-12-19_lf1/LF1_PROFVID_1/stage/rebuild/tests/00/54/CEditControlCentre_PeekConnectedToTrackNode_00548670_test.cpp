// Standalone behaviour test for CUserProfileManager::GetAntialiasing (0x00548670): portable copy of the row's model, class renamed CUserProfileManagerModel (the shared header's
// FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS layout block, retail offsets).
#include <cstdio>
#include <cstddef>

class CUserProfileManagerModel { public:
    unsigned long GetAntialiasing() const;
    unsigned char _pad_vg_0x00[0xc];
    bool UseNewProfileValues;                // +0x0c
    unsigned char _pad_vg_0x0d[0x38 - 0xd];
    unsigned long Antialiasing;              // +0x38
    unsigned char _pad_vg_0x3c[0x74 - 0x3c];
    unsigned long ScreenAspectRatio;         // +0x74
    unsigned char _pad_vg_0x78[0xf4 - 0x78];
    unsigned long AntialiasingNewProfile;    // +0xf4
    unsigned char _pad_vg_0xf8[0x128 - 0xf8];
    unsigned long ScreenAspectRatioNewProfile; // +0x128
};

unsigned long CUserProfileManagerModel::GetAntialiasing() const
{
    if (UseNewProfileValues)
        return AntialiasingNewProfile;
    return Antialiasing;
}

int main()
{
    typedef char ck_flag[offsetof(CUserProfileManagerModel, UseNewProfileValues) == 0x0c ? 1 : -1];
    typedef char ck_cur[offsetof(CUserProfileManagerModel, Antialiasing) == 0x38 ? 1 : -1];
    typedef char ck_new[offsetof(CUserProfileManagerModel, AntialiasingNewProfile) == 0xf4 ? 1 : -1];
    (void)sizeof(ck_flag); (void)sizeof(ck_cur); (void)sizeof(ck_new);

    CUserProfileManagerModel p;
    p.Antialiasing = 2;
    p.AntialiasingNewProfile = 5;
    p.UseNewProfileValues = false;
    unsigned long r0 = p.GetAntialiasing();
    p.UseNewProfileValues = true;
    unsigned long r1 = p.GetAntialiasing();
    if (r0 == 2 && r1 == 5) {
        printf("CEDITCONTROLCENTRE_00548670_TEST PASS\n");
        return 0;
    }
    printf("FAIL r0=%lu r1=%lu\n", r0, r1);
    return 1;
}
