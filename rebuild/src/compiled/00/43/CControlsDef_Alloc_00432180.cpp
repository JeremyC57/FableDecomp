// CControlsDef::Alloc() -- the def class's static allocator: `new CControlsDef` (the implicit default constructor inlined), or null when the
//   allocation fails
// Leaf: ?Alloc@CControlsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00432180, 82 bytes, static __fastcall (no arguments), plain `ret`.
// Identity (proven): Ego_r.pdb / FableWin.pdb ?Alloc@CControlsDef@@SIPAVCDefClassBase@@XZ; the object it builds stores vtable 0x01230E84
//   (RTTI .?AVCControlsDef@@, bases CParentDefClassBase / CDefClassBase / CDefPointeeBase / CResource), and the `operator new(0x50)` size
//   matches the class (CControlsDef::GetSizeofClass 0x00430470 returns 0x50). Callers: CompileDefsPlatformSpecific (0x0042F6DE),
//   CStartupDefinitionManager::InitAndCompilePlatformSpecific (0x00433C0C) and CGameDefinitionManager::InitAndCompile (0x0044D57F) register it.
// Callees: operator new @ 0x00BFEA1A (the `cmp esi,ebx ; je` is the new-expression's null guard), CResource::CResource() @ 0x009FBEC0.
// Shape: the inlined implicit constructor chain, then the most-derived vtable, then Controls' empty STLport vector (+0x3C/+0x40/+0x44 zeroed
//   from ebx); the Toggle* flags stay uninitialised.
// Model (agent DEF13, 2026-12-06, R522-7 PORT; PRIORITY def14 R1 form, def12_pdcbG ruling 4): was a row-local novtable chain with a declared
//   inline `CControlsDef() { }` (its CVectorMap had no destructor: a 1-instruction ??1CParentDefClassBase copy, an incomplete CControlsDef vftable).
//   Now the shared engine/CParentDefClassBase.h (FABLE_RETAIL_CPARENTDEFCLASSBASE: the inline base ctors, typed CDefString / CVectorMap members,
//   ~CParentDefClassBase compiler-generated) with CControlsDef declared here over it (engine/ has no CControlsDef.h): the Ego_r.pdb members at
//   retail offsets and the PDB def overrides (the complete vftable 0x01230E84). Ego_r.pdb and FableWin.pdb both mark CControlsDef's default
//   ctor, copy ctor, operator= and virtual dtor compiler-generated (R1): none is declared. This TU therefore emits, as pick-any COMDATs in
//   retail's form, the implicit ctor ??0CControlsDef@@QAE@XZ (0x00430430), ??_GCControlsDef@@UAEPAXI@Z (0x00430480) and ~CControlsDef
//   ??1CControlsDef@@UAE@XZ (0x004304A0); 0x00430430 and 0x00430480 are Option S thin rows of this one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CParentDefClassBase.h"
#include "engine/CActionInputControl.h"
#include "stlport/fable_containers.h"

class CPersistContext;
class CControlsDef : public CParentDefClassBase {                // vftable 0x01230E84 (RTTI .?AVCControlsDef@@ : CParentDefClassBase)
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();                // 0x00432180 (public static)
    virtual void Transfer(CPersistContext&);                     // slot 18 0x004330F0
    virtual void Copy(const CDefClassBase*);                     // slot 19 0x00431E70
    virtual unsigned long GetSizeofClass();                      // slot 20 0x00430470
    std::vector<CActionInputControl> Controls;                   // +0x3C
    bool ToggleZTarget;                                          // +0x48
    bool ToggleSpells;                                           // +0x49
    bool ToggleSneak;                                            // +0x4A
    bool ToggleExpressionMenu;                                   // +0x4B
    bool ToggleExpressionShift;                                  // +0x4C
    bool FlourishNeedsAttackButtonHeld;                          // +0x4D
};
FABLE_STATIC_ASSERT(offsetof(CControlsDef, Controls) == 0x3C);
FABLE_STATIC_ASSERT(sizeof(CControlsDef) == 0x50);

CDefClassBase* FABLE_FASTCALL CControlsDef::Alloc()
{
    return new CControlsDef;
}
