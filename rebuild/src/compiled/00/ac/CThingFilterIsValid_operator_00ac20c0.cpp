// Non-virtual member whose entire body calls one of its own virtuals; VC7.1
// tail-jumps through the vtable (slot 3). __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00ac20c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsBusy@CVertexBufferBase@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CVertexBufferBase.h"
bool CVertexBufferBase::IsBusy() const { return DoIsBusy(); }
