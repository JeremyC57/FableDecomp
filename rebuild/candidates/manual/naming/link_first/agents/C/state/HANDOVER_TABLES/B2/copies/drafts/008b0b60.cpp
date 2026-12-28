// CCombatSequenceGeneric::OnCreateSpecial(const std::map<CCharString, creator>& specials) -- fill a generic combat sequence from its def: a def with an empty ActionList names a special sequence (its instantiation name), which is created through the registered creator, given OnCreate and copied with CloneActions (CombatActions, NoAvailableActions); otherwise one combat action is made per EActionRegisteredType in the def's ActionList and pushed; then CreateCalled is set
// Leaf: ?OnCreateSpecial@CCombatSequenceGeneric@@UAEXABV?$map@VCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@ZU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@5@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B0B60, 432 bytes, thiscall, `ret 4`; vtable 0x01261D74 slot 19 (the only reference).
// Name: Ego_r.pdb and FableWin.pdb both carry the Leaf symbol (public virtual, one const map& argument).
// Callees: def vslot 10 CDefClassBase::GetInstantiationName (+0x28); CDefStringTable::GetString 0x009D49B0 on GDefStringTable 0x013CA828
//   (CDefString::GetString inline); _Rb_tree::_M_find 0x006F1360 (map::find inline, node compared with the header); the map's creator
//   (__fastcall, ecx = *Creature, edx = *Target); CCountedPointer<CCombatSequenceBase>::CCountedPointer(CCombatSequenceBase*) 0x006EF6F0;
//   sequence vslot 1 OnCreate (+4); std::vector<CCombatAction>::operator= 0x008B3180; CCharString::~CCharString 0x0099EAE0;
//   CCombatActionBase::GetPCombatActionFromEnum 0x00857430 (static __fastcall, hidden result); vector<CCombatAction>::_M_insert_overflow
//   0x008B3350; CCPPointerInfo::DeleteFunc (indirect) and operator delete 0x00BFE9BC in the three inline counted-pointer releases.
// Shape: `and esp,-8` frame; the special path is the fall-through. `Def->GetInstantiationName().GetString()` builds the name straight
//   in its slot (the CDefString -> CCharString conversion operator costs a copy + destructor instead). The creator is read into a local
//   before its arguments (`mov eax,[eax+14h]` ... `call eax`), and the enum is read before the creature/target (`mov edx,[eax]` first).
//   The counted-pointer constructor is called out of line but its body is visible (FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR), so
//   the sequence pointer and its count block stay in edi across the calls and the release uses the `dec` flags. The loop tail is
//   CCombatSequenceBase::PushAction 0x008B0B10 (defined just before this function in the same retail source file, real landed body
//   below) expanded inline: push_back + ++NoAvailableActions. The special path's copy is the protected helper
//   CCombatSequenceBase::CloneActions (Ego_r ?CloneActions@CCombatSequenceBase@@IAEXABV1@@Z 0x008EC0D0, between PushAction and
//   OnCreateSpecial; FableWin 0x02A37EB0); Fable.exe has no out-of-line body for it (PushAction ends 0x008B0B5F, this starts
//   0x008B0B60), so it was inlined here: vector operator= 0x008B3180 + the NoAvailableActions copy. The loop re-reads Def->ActionList's end each iteration.
// Model (agent BEH45, 2026-12-07, run uLC): the shared engine/CCombatSequenceBase.h (Ego_r.pdb members; NEW opt-in
//   FABLE_RETAIL_CCOMBATSEQUENCEBASE_CLONEACTIONS: the protected CloneActions declaration; _ACCESSORS: PushAction and the protected inline
//   GetCreature / GetTarget, FableWin.pdb) with its std::vector<CCombatAction> and engine/CCombatAction.h, was a row-local CCombatSequenceBase /
//   CCombatAction. The members are private in the shared class, so the derived body reads the creature and target through
//   GetCreature() / GetTarget() and sets CreateCalled through the qualified CCombatSequenceBase::OnCreate() (0x008B0650, `mov byte
//   [ecx+24h],1`, Ego_r + FableWin ?OnCreate@CCombatSequenceBase@@UAEXXZ, defined just before in the retail source and expanded here) --
//   the derived OnCreate rows' own pattern. Opt-ins: FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_ONCREATESPECIAL (engine/CCombatSequenceGeneric.h),
//   FABLE_RETAIL_CCOMBATACTIONBASE_GETPCOMBATACTIONFROMENUM (engine/CCombatActionBase.h). No extra compiler flags.
// Descriptive (not PDB) names: the typedef TSequenceCreator, the parameter `specials`, the locals.
// Inline-budget: auto_inline(off) / __declspec(noinline) through the next three switches -- the range helpers of vector<CCombatAction>::_M_insert_overflow; the home 0x008B3350 calls them (0x008B24F0 twice, 0x008B2530, 0x008B3010), without any one of the switches its copy here has that helper expanded. The row itself does not change.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/EActionRegisteredType.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_GETPCOMBATACTIONFROMENUM
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction.h"
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_CLONEACTIONS
#include "engine/CCombatSequenceBase.h"
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_ONCREATESPECIAL
#include "engine/CCombatSequenceGeneric.h"

typedef CCombatSequenceBase* (__fastcall* TSequenceCreator)(CThingCreatureBase&, CThingCreatureBase&);

void CCombatSequenceBase::OnCreate()
{
    CreateCalled = true;
}

void CCombatSequenceBase::PushAction(CCombatAction& action)
{
    CombatActions.push_back(action);
    ++NoAvailableActions;
}

inline void CCombatSequenceBase::CloneActions(const CCombatSequenceBase& other)
{
    CombatActions = other.CombatActions;
    NoAvailableActions = other.NoAvailableActions;
}

void CCombatSequenceGeneric::OnCreateSpecial(const std::map<CCharString, TSequenceCreator>& specials)
{
    if (Def->ActionList.empty()) {
        CCharString name = Def->GetInstantiationName().GetString();
        std::map<CCharString, TSequenceCreator>::const_iterator found = specials.find(name);
        if (found != specials.end()) {
            TSequenceCreator creator = (*found).second;
            CCountedPointer<CCombatSequenceBase> sequence(creator(GetCreature(), GetTarget()));
            sequence->OnCreate();
            CloneActions(*sequence);
        }
    }
    else {
        for (std::vector<EActionRegisteredType>::const_iterator it = Def->ActionList.begin(); it != Def->ActionList.end(); ++it) {
            CCombatAction action;
            EActionRegisteredType type = *it;
            action.CreatureAction = CCombatActionBase::GetPCombatActionFromEnum(type, GetCreature(), GetTarget());
            PushAction(action);
        }
    }
    CCombatSequenceBase::OnCreate();
}
