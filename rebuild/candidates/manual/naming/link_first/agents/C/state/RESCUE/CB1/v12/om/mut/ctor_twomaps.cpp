// COpinionReactionMaskDef::Alloc() -- the factory of the definition: new COpinionReactionMaskDef, 0x48 bytes
// Leaf: ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045DE51, 22 bytes, compiled for size, plain `ret`; CGameDefinitionManager::InitAndCompile takes its address at 0x0044D7D0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: operator new 0x00BFEA1A; the constructor that the compiler makes, 0x00456CE1, by the `jmp` at 0x0045DE5F.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_ALLOC
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)   // the compiler's own members of the class take the setting that holds here

#pragma pack(push,1)
class COpinionReactionMaskDef : public CParentDefClassBase { public: COpinionReactionMaskDef(); virtual void Transfer(class CPersistContext&); virtual void Copy(const CDefClassBase*); virtual unsigned long GetSizeofClass(); static CDefClassBase* FABLE_FASTCALL Alloc(); bool ReactionEnabledDefault; char pad_[2]; std::map<EOpinionReactionType, bool> ReactionEnabled; };
#pragma pack(pop)
COpinionReactionMaskDef::COpinionReactionMaskDef() { std::map<EOpinionReactionType, bool> other; }
CDefClassBase* FABLE_FASTCALL COpinionReactionMaskDef::Alloc()
{
    return new COpinionReactionMaskDef;
}
