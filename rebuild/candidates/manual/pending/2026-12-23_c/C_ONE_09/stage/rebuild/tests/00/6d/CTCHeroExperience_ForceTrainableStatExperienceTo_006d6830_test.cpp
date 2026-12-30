#include <stdio.h>

#include "engine/EHeroExperienceStatCategory.h"

class CTCHeroExperience { public:
    void ForceTrainableStatExperienceTo(EHeroExperienceStatCategory category, long value);
    char pad[0x18];
    long* stats;
};

int main() {
    long arr[8];
    for (int i = 0; i < 8; ++i) arr[i] = -999;
    CTCHeroExperience obj;
    obj.stats = arr;

    obj.ForceTrainableStatExperienceTo((EHeroExperienceStatCategory)3, 500);
    obj.ForceTrainableStatExperienceTo((EHeroExperienceStatCategory)5, -7);   /* negative -> clamp 0 */
    obj.ForceTrainableStatExperienceTo((EHeroExperienceStatCategory)0, 0);

    if (arr[3] == 500 && arr[5] == 0 && arr[0] == 0) {
        printf("OK_006d6830\n");
    } else {
        printf("FAIL %ld %ld %ld\n", arr[3], arr[5], arr[0]);
    }
    return 0;
}