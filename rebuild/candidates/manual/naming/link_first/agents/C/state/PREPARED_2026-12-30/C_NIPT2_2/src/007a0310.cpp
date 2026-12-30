// Leaf: ?Deactivate@CTCWillLightning@@AAEXXZ
// CTCWillLightning::Deactivate() -- start the deactivation phase and deactivate every beam toward the casting player
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A0310, 146 bytes (+14 int3), plain `ret`. Callers 0x007A03F3, 0x007A272C,
//         0x007A273A, 0x007A2B3F.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10; GetPItem 0x00A01B50; SetPItem 0x00A01B90;
//          CTCWillLightning::CLightningBeam::Deactivate(CIntelligentPointer<CThingCreatureBase>) 0x0079FE90 (by value, callee
//          destroys); operator delete 0x00BFE9BC. CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8.
// Shape: in states 3/2/1 the time base takes the current time (integer move), the state becomes 5 (deactivating), and each
//        beam (a local CCountedPointer copy, Data kept in ebp) gets Deactivate(m_cbpPlayer) -- the by-value intelligent
//        pointer is copy-built in the argument area (base ctor, vptr, SetPItem(other.GetPItem())).
// Layout: retail CTCWillLightning (vtable 0x0126C724): m_fTime +0x60, m_fTimeBase +0x64, m_lbBeams +0x68 (STLport list,
//         4 bytes), m_lsState +0x6C, m_cbpPlayer +0x70 (PDB +0x64/+0x68/+0x6C/+0x78/+0x7C).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_ACTIVATE_PASS26
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CCountedPointer.h"
#include "engine/CTCWillLightning.h"

void CTCWillLightning::Deactivate()
{
    if (m_lsState == ACTIVE || m_lsState == ACTIVATING || m_lsState == DELAYING) {
        m_fTimeBase = m_fTime;
        m_lsState = DEACTIVATING;
        for (std::list<CCountedPointer<CLightningBeam> >::iterator it = m_lbBeams.begin(); it != m_lbBeams.end(); ++it) {
            CCountedPointer<CLightningBeam> beam = *it;
            beam->Deactivate(m_cbpPlayer);
        }
    }
}
