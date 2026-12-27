// CHeroMorphDef::Alloc() -- the def factory: new CHeroMorphDef (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x004E373B when the block is not null
// Leaf: ?Alloc@CHeroMorphDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E4219, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CHeroMorphDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CHeroMorphDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroMorphDef::CHeroMorphDef() 0x004E373B (??0CHeroMorphDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CHeroMorphDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x68`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CHeroMorphDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E77E9 (Ego_r.pdb + FableWin.pdb), Copy 0x004E6F06 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E377F (FableWin.pdb name set only: one PDB).
// CTextureMorphs: no shared header models it; declared here as Ego_r.pdb has it (20 bytes there: CVectorMap<EHeroMorphType, CTextureMorphEntry> Morphs +0, no vptr), on the
//   shared engine/CVectorMap.h (retail 16 bytes: the vector +0, Compare +0xc, Dirty +0xd; the landed ctor 0x004E373B zeroes each map's vector and Dirty).
// CSkeletalMorphs: no shared header models it; declared here as Ego_r.pdb has it (20 bytes there: CVectorMap<unsigned long, CSkeletalMorphs::CEntry> Morphs +0, no vptr), on the
//   shared engine/CVectorMap.h (retail 16 bytes: the vector +0, Compare +0xc, Dirty +0xd; the landed ctor 0x004E373B zeroes each map's vector and Dirty).
// CParticleMorphs: no shared header models it; declared here as Ego_r.pdb has it (20 bytes there: CVectorMap<EHeroMorphType, CParticleMorphs::CEntry> Morphs +0, no vptr), on the
//   shared engine/CVectorMap.h (retail 16 bytes: the vector +0, Compare +0xc, Dirty +0xd; the landed ctor 0x004E373B zeroes each map's vector and Dirty).
// Enum EHeroMorphType: engine/EHeroMorphType.h defines it only under FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29; declared here as an MS
//   forward enum, as engine/CDegradableDef.h does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CVectorMap.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
#ifdef _MSC_VER
enum EHeroMorphType;
#else
enum EHeroMorphType { };
#endif
class CTextureMorphEntry;
class CTextureMorphs {
public:
    CVectorMap<EHeroMorphType, CTextureMorphEntry> Morphs;    // Ego_r +0x0
};
FABLE_STATIC_ASSERT(sizeof(CTextureMorphs) == 0x10);
class CSkeletalMorphs {
public:
    class CEntry;
    CVectorMap<unsigned long, CEntry> Morphs;    // Ego_r +0x0
};
FABLE_STATIC_ASSERT(sizeof(CSkeletalMorphs) == 0x10);
class CParticleMorphs {
public:
    class CEntry;
    CVectorMap<EHeroMorphType, CEntry> Morphs;    // Ego_r +0x0
};
FABLE_STATIC_ASSERT(sizeof(CParticleMorphs) == 0x10);
class CHeroMorphDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CHeroMorphDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    CTextureMorphs TextureMorphs;    // Ego_r +0x28
    CSkeletalMorphs SkeletalMorphs;    // Ego_r +0x3C
    CParticleMorphs ParticleMorphs;    // Ego_r +0x50
    CParticleMorphs IdleParticleMorphs;    // Ego_r +0x64
};
FABLE_STATIC_ASSERT(sizeof(CHeroMorphDef) == 0x68);

CDefClassBase* FABLE_FASTCALL CHeroMorphDef::Alloc()
{
    return new CHeroMorphDef;
}