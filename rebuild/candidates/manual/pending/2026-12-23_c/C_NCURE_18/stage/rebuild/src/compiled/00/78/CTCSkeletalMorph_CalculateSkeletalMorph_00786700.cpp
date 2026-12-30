// CTCSkeletalMorph::CalculateSkeletalMorph() -- rebuild the skeletal morph: clear its parameters, then for every morph entry fetch the named morph target from the (lazily created) resource manager, wrap it in a new counted morph parameter, add it and set its value; finally drop the cached combined morph
// Leaf: ?CalculateSkeletalMorph@CTCSkeletalMorph@@ABEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786700, 368 bytes (`ret`).
// Callees: C3DSkeletalMorph::Reset 0x00A45410 / AddMorphParameter 0x00A45470 / NotifyParamUpdate 0x00A45330 (names: Ego_r.pdb, FableWin.pdb,
//          Ego_d.pdb; class: engine/C3DSkeletalMorph.h); CCountedPointer<CSkeletalMorphResourceManager>::Reset 0x004A9A80 on the global
//          0x013BAB10; CSkeletalMorphResourceManager::GetMorphTarget 0x006C3620; C3DSkeletalMorphParameter ctor 0x00A455A0 and
//          SetCurrentValue 0x00A45370; DeleteData<C3DSkeletalMorphParameter> 0x00786A30 (__fastcall deleter in the count block);
//          operator new 0x00BFEA1A, malloc 0x00BFEA0E (the map header), operator delete 0x00BFE9BC.
// Layout: the shared engine/CTCSkeletalMorph.h; CSkeletalMorphResourceManager vtable 0x01238F84, CachedMorphs header +4, count +8.
// Shape: the manager's map is its own member object (inline ctor), so the vtable store precedes the header malloc; the
//          parameter's count block is a `new SCountBlock(1, DeleteData, object)` expression; the counted-pointer dtor nulls both words.
// NF52 (round 7): moved onto the shared headers: the made-up global g_SkeletalMorphResourceManager (0x013BAB10) is
//   CTBaseSingleton<CSkeletalMorphResourceManager>::PClass reached through the inline static Get() (engine/CTBaseSingleton.h:
//   `if (PClass.IsNull()) PClass.Reset(new T); return *PClass;`, Reset out of line 0x004A9A80), the manager is
//   engine/CSkeletalMorphResourceManager.h (overlay opt-ins _INLINE_CTOR and _GETMORPHTARGET, PDB GetMorphTarget returns a
//   non-const reference), the counted pointers are engine/CCountedPointer.h, CCharString is fable_string.h. Local
//   SCountBlock / CCountedPointer / CMorphMap / CSkeletalMorphResourceManager / CCharString models deleted.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<C3DSkeletalMorphParameter> is 0x00786A30
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // only declared: Reset<CSkeletalMorphResourceManager> is 0x004A9A80
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_INLINE_CTOR
#define FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_GETMORPHTARGET
#define FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_IMPLICIT_DTOR   // ??_G 0x004AE3B0
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32   // 0x004A7D00 as in Fable.exe
// Inline-budget: FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32 (shared header) -- the copy of 0x004A7D00 has the bytes of its home with it
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSkeletalMorphResourceManager.h"
#define FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
#include "engine/C3DSkeletalMorph.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32   // declares CalculateSkeletalMorph
#include "engine/CTCSkeletalMorph.h"

void CTCSkeletalMorph::CalculateSkeletalMorph() const
{
    PSkeletalMorph->Reset();
    for (std::vector<CSkeletalMorph>::const_iterator morph = Morphs.begin(); morph != Morphs.end(); ++morph) {
        CCountedPointer<C3DSkeletalMorphTarget> target = CSkeletalMorphResourceManager::Get().GetMorphTarget(morph->Name);
        CCountedPointer<C3DSkeletalMorphParameter> parameter(new C3DSkeletalMorphParameter(*target.Data));
        PSkeletalMorph->AddMorphParameter(parameter);
        parameter->SetCurrentValue(morph->Strength);
    }
    PSkeletalMorph->NotifyParamUpdate();
}