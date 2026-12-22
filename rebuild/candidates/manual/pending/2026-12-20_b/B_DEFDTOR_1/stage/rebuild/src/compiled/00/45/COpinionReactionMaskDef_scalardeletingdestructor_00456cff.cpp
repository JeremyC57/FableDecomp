// Leaf: ?COpinionReactionMaskDef_scalar_deleting_destructor@@YIPAXPAVCOpinionReactionMaskDef@@HI@Z
#pragma optimize("s",on)
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_OPINION_FILTER_PASS27   // enum EOpinionReactionType
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
typedef std::pair<const EOpinionReactionType, bool> CReactionPair;
typedef std::_Rb_tree<EOpinionReactionType, CReactionPair, std::_Select1st<CReactionPair>, std::less<EOpinionReactionType>, std::allocator<CReactionPair> > CReactionTree;
class COpinionReactionMaskDef { public:
    char pad[0x3c];
    CReactionTree m;   // ReactionEnabled, map<EOpinionReactionType, bool> (Ego_r.pdb)
};

void* __fastcall COpinionReactionMaskDef_scalar_deleting_destructor(COpinionReactionMaskDef* def, int, unsigned int flags)
{
    def->m.~CReactionTree();
    ((CParentDefClassBase*)(def))->CParentDefClassBase::~CParentDefClassBase();
    if (flags & 1)
        operator delete(def);
    return def;
}