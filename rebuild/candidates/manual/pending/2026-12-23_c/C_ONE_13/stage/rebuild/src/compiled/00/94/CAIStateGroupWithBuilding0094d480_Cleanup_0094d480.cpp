// Leaf: ?UnRegisterGameMaster@CTCTavernGame@@QAEXXZ
// CTCTavernGame::UnRegisterGameMaster() -- clears the pointer to the game master at +0xd0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094D480, length 69 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem
// @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 -- all on the 8-byte frame temporary (vtable 0x0123E7E0).
//
// Shape: `PGameMaster = 0` goes through a converting CIntelligentPointer temporary (base constructor, vtable
// store, SetPItem(0)) and the inline assignment `SetPItem(other.GetPItem())`, then the temporary's destructor.
// The manifest label "CAIStateGroup_MinionPutOutFires::Cleanup" is propagated from a byte-identical body: that class is
// 28 bytes (PDB) and keeps PBuildingOnFire at +0x14, while this body assigns the pointer at +0xd0.
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_UNREGISTERGAMEMASTER_ONE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CTCTavernGame.h"



void CTCTavernGame::UnRegisterGameMaster()
{
    PGameMaster = 0;
}