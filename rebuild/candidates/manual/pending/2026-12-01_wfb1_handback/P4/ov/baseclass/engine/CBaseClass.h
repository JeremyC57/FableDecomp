#ifndef FABLE_ENGINE_CBASECLASS_H
#define FABLE_ENGINE_CBASECLASS_H
// Retail layout (hand-written; Ego_r.pdb has no members): the root polymorphic base. RTTI .?AVCBaseClass@@ (no bases);
// vtable 0x01231710, slot 0 scalar deleting dtor 0x004371F0, which calls ~CBaseClass 0x0099A2E0 (one vtable store).
// The default ctor is out of line (0x0099A2D0: `mov eax,ecx; mov [eax],0x01231710; ret`): Ego_r.pdb places
// ??0CBaseClass@@QAE@XZ / ??1CBaseClass@@UAE@XZ side by side (0x00B01F20 / 0x00B01F30, one .cpp) and FableWin.pdb does the
// same (0x03044700 / 0x03044720), and 1,225 landed rows call 0x0099A2D0. The copy ctor is the implicit one: FableWin.pdb
// emits ??0CBaseClass@@QAE@ABV0@@Z beside the compiler-generated ??_E (0x018CD7E0), and retail expands it inline (a bare
// vtable store in a derived copy ctor, landed chunk 577 0x00DCEDF0 / chunk 578 0x00F05F30: write `: CBaseClass(other)`).
#include "rebuild_abi.h"

class CBaseClass {
public:
    CBaseClass();                                                        // 0x0099A2D0
#ifdef FABLE_RETAIL_CBASECLASS_INLINE_DTOR
    // wfb1 P4 opt-in (HEADER_QUEUE "CBaseClass inline dtor"; rows 0x0099A410 ~CInitBaseClass, 0x0099A470): the destructor is inline in
    // retail's BaseClass.cpp neighbours (0x0099A300, 0x0099A410, 0x0099A430 end in the bare 0x01231710 store); 0x0099A2E0 is its out-of-line copy.
    virtual ~CBaseClass() { }                                            // slot 0  0x0099A2E0
#else
    virtual ~CBaseClass();                                               // slot 0  0x0099A2E0
#endif
};
FABLE_STATIC_ASSERT(sizeof(CBaseClass) == 0x4);

#endif // FABLE_ENGINE_CBASECLASS_H
