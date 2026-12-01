// CInitBaseClass::~CInitBaseClass() -- this class's vftable, the validity flag cleared (and the live-instance counter decremented) when set,
//   then the inline ~CBaseClass (its vftable store)
// Leaf: ??1CInitBaseClass@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A410, 29 bytes, thiscall.
// Identity: the vftables stored are 0x0129A7CC (RTTI .?AVCInitBaseClass@@ : CBaseClass) and 0x01231710 (CBaseClass); Ego_r.pdb / FableWin.pdb
//   ??1CInitBaseClass@@UAE@XZ (the spelling row 0x009A5800 binds here).
// wfb1 (2026-12-01): was a stand-in method storing both vftable addresses as numbers; now the engine header's destructor.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CBASECLASS_INLINE_DTOR
#include "engine/CInitBaseClass.h"

extern int g_initCount; // 0x013bca14

CInitBaseClass::~CInitBaseClass()
{
    if (Valid == 1)
    {
        --g_initCount;
        Valid = 0;
    }
}
