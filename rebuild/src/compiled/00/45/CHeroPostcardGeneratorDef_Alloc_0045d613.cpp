// CHeroPostcardGeneratorDef::Alloc() -- the def factory: new CHeroPostcardGeneratorDef (operator new 0x00BFEA1A, 0x5C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CHeroPostcardGeneratorDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045D613, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CHeroPostcardGeneratorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb);
//   vftable 0x01233CB4 (RTTI .?AVCHeroPostcardGeneratorDef@@ : CParentDefClassBase); push 0x5C = sizeof(CHeroPostcardGeneratorDef) (row assert).
// Shape: `return new CHeroPostcardGeneratorDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase()
//   0x00430370 (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CHeroPostcardGeneratorDef vftable store (/Os: `pop ecx`);
//   the vector members' default ctors are empty.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CHeroPostcardGeneratorDef's default ctor (and copy ctor / dtor) compiler-generated, so none is
//   declared; VC7.1 expands the implicit ctor here as retail did and emits its COMDAT ??0CHeroPostcardGeneratorDef@@QAE@XZ, the retail out-of-line copy 0x0045686D.
// Class: no engine header models CHeroPostcardGeneratorDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc; members as the landed
//   operator= row 0x0045D5D3) on the shared engine/CParentDefClassBase.h retail model, with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r
//   order; retail offsets = Ego_r - 4 (Ego_r's CParentDefClassBase is 0x3D, retail 0x39 packed). C2DVector and C3DVector are packed (alignment 1) in both PDBs'
//   type records (Ego_r 0x9EBE / 0x2783, FableWin 0x9B09 / 0x2460: `packed`), so the two C2DVector and the C3DVector follow the parent unaligned (+0x39 / +0x41 /
//   +0x49) while the float is 4-aligned (+0x58); C2DVector via its FABLE_RETAIL_C2DVECTOR packed form, C3DVector (no packing directive in its header) included
//   under pack(1) as the landed 0x0045D5D3 does. sizeof and offsets asserted against the retail push.
// Overrides: both PDBs' type records declare Transfer / Copy / GetSizeofClass; retail vftable 0x01233CB4 slots 18 / 19 / 20 = Transfer 0x00456883, Copy 0x0045D5CE,
//   GetSizeofClass 0x0045687F (landed rows).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/C2DVector.h"
#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)
#include <stddef.h>
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CHeroPostcardGeneratorDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    C2DVector MeshAreaTLPos;               // +0x39 (Ego_r +0x3D)
    C2DVector MeshAreaBRPos;               // +0x41 (Ego_r +0x45)
    C3DVector DollCentreOffset;            // +0x49 (Ego_r +0x4D)
    float     DollBoundingSphereRadius;    // +0x58 (Ego_r +0x5C)
};
FABLE_STATIC_ASSERT(sizeof(CHeroPostcardGeneratorDef) == 0x5C);
FABLE_STATIC_ASSERT(offsetof(CHeroPostcardGeneratorDef, MeshAreaTLPos) == 0x39);
FABLE_STATIC_ASSERT(offsetof(CHeroPostcardGeneratorDef, DollCentreOffset) == 0x49);
FABLE_STATIC_ASSERT(offsetof(CHeroPostcardGeneratorDef, DollBoundingSphereRadius) == 0x58);

CDefClassBase* FABLE_FASTCALL CHeroPostcardGeneratorDef::Alloc()
{
    return new CHeroPostcardGeneratorDef;
}