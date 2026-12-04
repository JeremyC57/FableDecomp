#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCHitLocations.h"

int main()
{
    union { unsigned long alignment; unsigned char bytes[sizeof(CTCHitLocations)]; } storage;
    unsigned long locations[32];
    for (unsigned i = 0; i <= 32; ++i) {
        std::memset(storage.bytes, 0xa5, sizeof(storage.bytes));
        const NHitLocations::CHitLocation* expected = i == 32 ? 0 :
            reinterpret_cast<const NHitLocations::CHitLocation*>(&locations[i]);
        std::memcpy(storage.bytes + 0x18, &expected, sizeof(expected));
        const CTCHitLocations* component = reinterpret_cast<const CTCHitLocations*>(storage.bytes);
        if (component->GetPDefaultHitLocation() != expected) return 1;
    }
    std::puts("DE_814bf0_OK 33 original component layout cases");
    return 0;
}
