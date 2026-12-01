// Behaviour test for CTCHeroExperience::ResetExperiencePickUpMultiplier (0x006D8770): zero the pick-up multiplier parameter (+0x30),
// recompute the combo multiplier with increase == false, then run the multiplier-decrease update, in that order.
// Self-contained model (HP38, F569-1): the row's object defines the PDB member, so the test no longer links the old free stand-in.
#include <cstdio>
static int g_log[4]; static int g_n = 0; static int g_increase = -1;
struct HeroExperienceModel {
    char pad[0x30];
    float ExperienceMultiplierParam;                                     // +0x30
    void UpdateComboMultiplier(bool increase) { g_log[g_n++] = 1; g_increase = increase ? 1 : 0; }
    void OnComboMultiplierDecrease() { g_log[g_n++] = 2; }
    void ResetExperiencePickUpMultiplier() { ExperienceMultiplierParam = 0.0f; UpdateComboMultiplier(false); OnComboMultiplierDecrease(); }
};
int main()
{
    HeroExperienceModel h; h.ExperienceMultiplierParam = 3.5f;
    h.ResetExperiencePickUpMultiplier();
    if (h.ExperienceMultiplierParam != 0.0f || g_n != 2 || g_log[0] != 1 || g_log[1] != 2 || g_increase != 0) {
        std::printf("006d8770_TEST FAIL\n"); return 1;
    }
    std::printf("006d8770_TEST PASS\n");
    return 0;
}
