// CArenaCreatureDef::Copy(const CDefClassBase* other) -- slot 19: *this = the other def (tail call to operator=)
// Leaf: ?Copy@CArenaCreatureDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F25F00, 5 bytes: `jmp 0x00F25F10`.
// Identity: slot 19 of vtable 0x012FB358 (CArenaCreatureDef; slots 18 and 20 are its landed Transfer 0x00F25E70 and GetSizeofClass 0x00F25E10); Ego_r.pdb and FableWin.pdb
//   ?Copy@CArenaCreatureDef@@UAEXPBVCDefClassBase@@@Z. The callee is the landed ??4CArenaCreatureDef@@QAEAAV0@ABV0@@Z 0x00F25F10.
// Was the free-function forwarder stand-in Forward.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENACREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENACREATUREDEF_ASSIGN_DECL
#include "engine/CArenaCreatureDef.h"
void CArenaCreatureDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CArenaCreatureDef*>(other);
}
