// Behaviour test for PKCDefaultFileManager::GetUnitSize (0x00C19F90): gives back the word at +0x84; the words around it hold other values.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#include "libpk/PKCDefaultFileManager.h"

int main()
{
    unsigned long object[0x24];
    memset(object, 0x5A, sizeof(object));
    object[0x84 / 4] = 0xDEADBEEFu;
    unsigned long got = reinterpret_cast<PKCDefaultFileManager*>(object)->GetUnitSize();
    if (got == 0xDEADBEEFu)
    {
        printf("GETTER_FIELD84_TEST PASS\n");
        return 0;
    }
    printf("GETTER_FIELD84_TEST FAIL got=%08lX\n", got);
    return 1;
}
