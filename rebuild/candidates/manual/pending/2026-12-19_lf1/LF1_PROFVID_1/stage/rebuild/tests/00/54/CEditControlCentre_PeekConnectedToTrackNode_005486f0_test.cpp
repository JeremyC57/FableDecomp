// Standalone behaviour test for CUserProfileManager::GetScreenAspectRatio (0x005486f0): portable copy of the row's model, class renamed CUserProfileManagerModel (the shared header's
// FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS layout block, retail offsets).
#include <cstdio>
#include <cstddef>

class CUserProfileManagerModel { public:
    unsigned long GetScreenAspectRatio() const;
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

unsigned long CUserProfileManagerModel::GetScreenAspectRatio() const
{
    if (UseNewProfileValues)
        return ScreenAspectRatioNewProfile;
    return ScreenAspectRatio;
}

int main()
{
    typedef char ck_flag[offsetof(CUserProfileManagerModel, UseNewProfileValues) == 0x0c ? 1 : -1];
    typedef char ck_cur[offsetof(CUserProfileManagerModel, ScreenAspectRatio) == 0x74 ? 1 : -1];
    typedef char ck_new[offsetof(CUserProfileManagerModel, ScreenAspectRatioNewProfile) == 0x128 ? 1 : -1];
    (void)sizeof(ck_flag); (void)sizeof(ck_cur); (void)sizeof(ck_new);

    CUserProfileManagerModel p;
    p.ScreenAspectRatio = 2;
    p.ScreenAspectRatioNewProfile = 5;
    p.UseNewProfileValues = false;
    unsigned long r0 = p.GetScreenAspectRatio();
    p.UseNewProfileValues = true;
    unsigned long r1 = p.GetScreenAspectRatio();
    if (r0 == 2 && r1 == 5) {
        printf("CEditControlCentre_005486f0_TEST PASS\n");
        return 0;
    }
    printf("FAIL r0=%lu r1=%lu\n", r0, r1);
    return 1;
}
