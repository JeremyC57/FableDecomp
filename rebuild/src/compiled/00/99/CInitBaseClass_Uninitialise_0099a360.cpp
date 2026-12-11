// CInitBaseClass::Uninitialise() -- if the object is initialised (Valid), decrement the global initialised-object counter and clear Valid
// Leaf: ?Uninitialise@CInitBaseClass@@IAEXXZ
// Identity: Ego_r.pdb ?Uninitialise@CInitBaseClass@@IAEXXZ (0x00B01FB0, beside Initialise IAE_N 0x00B01FA0) and FableWin.pdb
//   ?Uninitialise@CInitBaseClass@@IAEXXZ (0x03044AB0): protected, non-virtual. Retail 0x0099A360 follows Initialise 0x0099A350
//   (`mov al,1 ; mov [ecx+4],al`) and IsValid 0x0099A330 (`mov al,[ecx+4]`); derived Uninitialise bodies (CScratchBuffer
//   0x009F4950, CFrameRateSmoother 0x0049BA20, CPlayer 0x00487AF0, CSystemManager 0x009A60D0, CEngine 0x00B25D80) chain to it.
// Retail: `cmp byte [ecx+4],1 ; jne ret ; dec dword [0x013BCA14] ; mov byte [ecx+4],0 ; ret`.
// (Superseded by the C32W note below.) The counter 0x013BCA14 kept the spelling this row had bound (`g_count`; reloc_bindings also lists g_initCount /
//   g_initialisedCount_013bca14 for it: an existing split, not widened here).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CInitBaseClass::Uninitialise strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x0099A410, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Was: an out-of-line body over `extern int g_count; // 0x013BCA14` (strong). The body is now the header's inline one
//   (FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32, engine/CInitBaseClass.h), whose counter is
//   `GNoInitClassesInitialised` (Ego_d.pdb public `?GNoInitClassesInitialised@@3KA`: one PDB set), so the relocation at 0x013BCA14 is
//   now spelt with that name (TABLE_CHANGES: replaces the stand-in `?g_count@@3HA`).
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#define FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32
#include "engine/CInitBaseClass.h"
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CInitBaseClass::Uninitialise out of line as a pick-any COMDAT (retail 0x0099A360 is
// that out-of-line copy). Internal to this TU; never called.
// The member is protected, so the reference is taken through an anonymous derived class that is never instantiated (nf88, 0x008C1600).
class CUninitialiseReference : public CInitBaseClass {
public:
    static void (CInitBaseClass::*Reference())();
};
// Out of class, so it is an ordinary (not inline) function that VC7.1 compiles even though nothing calls it.
void (CInitBaseClass::*CUninitialiseReference::Reference())()
{
    return &CUninitialiseReference::Uninitialise;
}
}
