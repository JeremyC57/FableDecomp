// COpinionSourceDef::Alloc() -- the def factory: new COpinionSourceDef (operator new 0x00BFEA1A, 0xC8 bytes), then a tail jump to the out-of-line default constructor 0x00456FFE when the block is not null
// Leaf: ?Alloc@COpinionSourceDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045F15F, 25 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@COpinionSourceDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new COpinionSourceDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionSourceDef::COpinionSourceDef() 0x00456FFE (??0COpinionSourceDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models COpinionSourceDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets (ProducedOpinion +0x3c, ReactionFlag +0x50 and OpinionProduced
//   +0x6c are the three member ctor calls of the landed ctor 0x00456FFE; +0x64 / +0x68 / +0x6c / +0x78 as the landed CTCOpinionSource::SetupFromDef
//   0x007713C0 reads them); sizeof asserted against the retail `push 0xC8`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' COpinionSourceDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0045F178 (Ego_r.pdb + FableWin.pdb), Copy 0x0045EE96 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457028 (Ego_r.pdb + FableWin.pdb).
// COpinionSet: the shared model in engine/CTCCreatureOpinionOfHero.h (CArray<float> OpinionValues, 12 bytes; its _SERIALISE section).
// Enum EOpinionReactionType: engine/EOpinionReactionType.h defines it only under pass macros (three variants); declared here as an MS forward
//   enum, as engine/CTCCreatureOpinionOfHero.h does for EOpinionAttitudeType.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/EOpinion.h"
#include "stlport/fable_map.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
#ifdef _MSC_VER
enum EOpinionReactionType;
#else
enum EOpinionReactionType { };
#endif
class COpinionSourceDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    COpinionSourceDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::map<EOpinion, float> ProducedOpinion;    // Ego_r +0x40
    bool AlwaysAwareOf;    // Ego_r +0x50
    bool UnknownThreatSource;    // Ego_r +0x51
    bool ReactNonstop;    // Ego_r +0x52
    bool ReactToSelfPermitted;    // Ego_r +0x53
    bool ReactionFlagDefault;    // Ego_r +0x54
    std::map<EOpinionReactionType, bool> ReactionFlag;    // Ego_r +0x58
    bool UseNavLineOfSight;    // Ego_r +0x68
    bool WitnessesWillNotAttack;    // Ego_r +0x69
    bool WitnessesWillOverrideFactionEnemy;    // Ego_r +0x6A
    bool BypassesPersonality;    // Ego_r +0x6B
    bool RelativeEffect;    // Ego_r +0x6C
    long RestrictToFactionAndAllies;    // Ego_r +0x70
    bool RestrictToFactionIsReversed;    // Ego_r +0x74
    COpinionSet OpinionProduced;    // Ego_r +0x78
    bool ReactionFlags[79];    // Ego_r +0x88
};
FABLE_STATIC_ASSERT(sizeof(COpinionSourceDef) == 0xC8);

CDefClassBase* FABLE_FASTCALL COpinionSourceDef::Alloc()
{
    return new COpinionSourceDef;
}