// CTCWillLightning::~CTCWillLightning() -- clear the beams, end the effects of the right and the left hand when they are alive, then the members
// Leaf: ??1CTCWillLightning@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A07F0, 1413 bytes.
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_ACTIVATE_PASS26
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL
#define FABLE_RETAIL_VT_CTCWILLLIGHTNING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"
#include "engine/CTCWillLightning.h"
#include "engine/ThingAlive.h"
typedef CCountedPointer<CTCWillLightning::CLightningBeam> TBeam;
extern template void std::_List_base<TBeam, std::allocator<TBeam> >::clear();   // 0x007A3910, called
CTCWillLightning::~CTCWillLightning()
{
    m_lbBeams.clear();
    if (IS_THING_ALIVE(m_tpRightHandEffect)) {
        CTCDParticleEmitter* emitter = 0;
        m_tpRightHandEffect->GetTC(&emitter);
        emitter->EnterTimelineEnd();
    }
    if (IS_THING_ALIVE(m_tpLeftHandEffect)) {
        CTCDParticleEmitter* emitter = 0;
        m_tpLeftHandEffect->GetTC(&emitter);
        emitter->EnterTimelineEnd();
    }
}
