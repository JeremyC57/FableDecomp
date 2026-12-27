// C3DAnimation2::~C3DAnimation2() -- gives the animation's memory back to the pool, then the instance list, the counted pointers and both base classes end
// Leaf: ??1C3DAnimation2@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4EEC0, 203 bytes; class tables 0x0129D548 (C3DAnimationStats) and 0x0129D534 (CMovableResource, +0x2C).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CMovableResourceMemoryPool::FreeResource 0x00A62ED0, the end of the instance list, the release functions of the three counted pointers, ~C3DAnimationStats 0x00A4EB50.
// Unit: the compiler's thunk 0x00A55400 (slot 0 of the table 0x0129D534) comes from this file; its row includes it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_INSTANCELIST
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBaseObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DAnimation2.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMovableResourceMemoryPool.h"

C3DAnimation2::~C3DAnimation2()
{
    if (MemoryPool && MemoryHandle != -1)
        MemoryPool->FreeResource(MemoryHandle);
}
