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

#if (defined(FABLE_TEST_ARENA_SCRIPT_BASE_PASS33) || defined(FABLE_TEST_FIREHEART_INIT_PASS33)) && defined(FABLE_TEST_LINK_SUBJECT) && defined(_MSC_VER)
// The fixture services track construction and destruction. The in-game
// script copy supplies its own vtable and both deleting destructors.
class __declspec(novtable) CBaseClass {
#else
class CBaseClass {
#endif
public:
    CBaseClass();                                                        // 0x0099A2D0
    virtual ~CBaseClass();                                               // slot 0  0x0099A2E0
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CBaseClass) == 0x4);

#ifdef FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
// Inline-budget: the retail base deleting destructor calls the base destructor.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
inline CBaseClass::~CBaseClass()
{
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#endif // FABLE_ENGINE_CBASECLASS_H
