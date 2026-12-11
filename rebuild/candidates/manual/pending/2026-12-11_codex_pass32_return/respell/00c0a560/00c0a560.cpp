// Leaf: ?GetCustomDrivers@CSoundSystem@@UAEPAVCCustomDrivers@LHA@@XZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CSoundSystem.h"

LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers()
{
    return CustomDrivers;
}
