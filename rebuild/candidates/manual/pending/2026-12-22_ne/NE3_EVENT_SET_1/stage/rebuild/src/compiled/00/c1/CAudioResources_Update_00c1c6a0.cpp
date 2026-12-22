// Leaf: ?Update@CAudioResources@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;

void CAudioResources::Update()
{
    PKCProtectionInstance lock(&g_soundLock);
    UpdateSourcePositions();
}
