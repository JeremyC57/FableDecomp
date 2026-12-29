// Size mode: 0x004DEC1C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CPersistContext { public: template <class T> void Transfer(T& value); };
// Leaf: ?Transfer@CCoinGameObstacleDef@@UAEXAAVCPersistContext@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `S` replaced by the shared header
//   engine/CCoinGameObstacleDef.h (declaration line 23, virtual, opt-in FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26 + FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?Transfer@S@@QAEXPAVCPersistContext@@@Z. Fields by offset: none.
//   Prerequisite includes (unknown types of the header alone): engine/CDefClassBase.h.
#define FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
#include "engine/CCoinGameObstacleDef.h"
void CCoinGameObstacleDef::Transfer(CPersistContext & ctx_ref)
{
    CPersistContext * ctx = &ctx_ref; ctx->Transfer(*(float*)(reinterpret_cast<char*>(this) + 0x28)); }