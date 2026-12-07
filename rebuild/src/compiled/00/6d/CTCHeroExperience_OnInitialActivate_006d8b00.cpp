// CTCHeroExperience::OnInitialActivate() -- size the attack history to ten "no attack" records, re-evaluate every trainable stat's
//   abilities (silently), then announce the level change
// Leaf: ?OnInitialActivate@CTCHeroExperience@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8B00, 71 bytes (+9 int3 padding), `ret`. CTCHeroExperience vtable 0x0125F6C4 slot 6.
// Names: Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCHeroExperience@@UAEXXZ (public virtual), the vftable's slot 6 spelling.
// Callees: std::list<pair<EDamageAttribute,long> >::resize(size_type, const pair&) 0x006DB9D0 (out of line; the landed row's self, STLport
//   spelling; declared by stlport/fable_containers.h FABLE_RETAIL_STLP_LIST_RESIZE_DECL, the opt-in granted to agent DEF34),
//   CTCHeroExperience::UpdateAbilitiesForStat 0x006D8170 and OnStatLevelChange 0x006D83B0 (private, Ego_r.pdb / FableWin.pdb;
//   engine/CTCHeroExperience.h UPGRADESTAT).
// Shape: the {DAMAGE_NULL, 0} pair temporary is stored after its address and the count are pushed (a value temporary bound to the const
//   reference), then the ten-stat loop with silent = true and OnStatLevelChange(false).
// Port (agents DEF33 / DEF34): was a row-local CTCHeroExperience_Retail model (made-up CAttackHistoryList / SAttackRecord, QAEXXZ). Now
//   engine/CTCHeroExperience.h FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES (AttackHistory std::list<std::pair<EDamageAttribute,long> > +0x50).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_RESIZE_DECL
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPGRADESTAT
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::OnInitialActivate()
{
    AttackHistory.resize(10, std::pair<EDamageAttribute, long>(DAMAGE_NULL, 0));
    for (long stat = 0; stat < 10; ++stat)
        UpdateAbilitiesForStat((EHeroTrainableStatType)stat, true);
    OnStatLevelChange(false);
}
