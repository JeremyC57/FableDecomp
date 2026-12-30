// CTCWillLightning::CLightningBeam::Deactivate(CIntelligentPointer<CThingCreatureBase>) -- stop an active beam (states 1/2/3): freeze its destination at the current end point and deactivate every child beam; a beam with children (unless already in state 2) waits for them (state 6 from 1, else 4); otherwise it starts deactivating (state 5) and plays the def's hit sound criteria on a live target, or at the end point through the live caster when the beam is not temporary
// Leaf: ?Deactivate@CLightningBeam@CTCWillLightning@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079FE90, 580 bytes (+ int3 padding), `ret 8` (by-value intelligent pointer, callee destroys).
// Callees: CBaseIntelligentPointer ctor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (pointer
//   vtable 0x0123E7D8); itself (child beams); CVectorMap LowerBound 0x0040F020; CDefStringTable::GetString 0x009D49B0
//   (GDefStringTable 0x013CA828); CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00 / PlayUnattachedCriteria 0x0066BDF0
//   (FableWin.pdb signatures); ~CCharString 0x0099EAE0; operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CTCWillLightning::CLightningBeam up to the child list (+0x4c); the retail STLport list is 4 bytes (PDB 12),
//   so the later members sit 8 lower (m_bTemporary +0x50, PDef +0x74); the sound name is the def's EndAttackeeSound (+0x11c,
//   engine/CSpecialAbilitiesLightningSpellDef.h). Model shared with the landed CTCWillLightning::Deactivate 0x007A0310 and
//   CLightningBeam::IsTargetValid 0x0079FD90.
// Shape: the list size() is the counting loop (`size() != 0`); the interface lookup uses the one-ternary entry pick.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_FRAMEUPDATE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYUNATTACHEDCRITERIA
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_ACTIVATE_PASS26
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCWillLightning.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"

void CTCWillLightning::CLightningBeam::Deactivate(CIntelligentPointer<CThingCreatureBase> player)
{
    if (m_lsState == ACTIVE || m_lsState == ACTIVATING || m_lsState == DELAYING) {
        m_vDestination = m_vEndPos;
        for (std::list<CCountedPointer<CLightningBeam> >::iterator it = m_lChildren.begin(); it != m_lChildren.end(); ++it) {
            CCountedPointer<CLightningBeam> child = *it;
            child->Deactivate(player);
        }
        if (m_lsState != ACTIVATING && m_lChildren.size() != 0) {
            if (m_lsState == DELAYING)
                ChangeState(DEAD);
            else
                ChangeState(DEACTIVATINGCHILDREN);
            return;
        }
        ChangeState(DEACTIVATING);
        if (IS_THING_ALIVE(m_tcpTarget)) {
            CTCSoundPlayer* sound;
            if (m_tcpTarget->GetTC(&sound))
                sound->PlayAttachedCriteria(PDef->EndAttackeeSound, true, false, false, -1);
        } else if (IS_THING_ALIVE(player) && !m_bTemporary) {
            CTCSoundPlayer* sound;
            if (player->GetTC(&sound))
                sound->PlayUnattachedCriteria(PDef->EndAttackeeSound, m_vEndPos, false, false);
        }
    }
}
