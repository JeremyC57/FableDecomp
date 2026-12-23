// NCreatureMode::CModeGuildmasterPowerUpHeal::CModeGuildmasterPowerUpHeal(CThing& thing,float seconds) -- initialise the power-up filter, empty effect lists and duration.
// Leaf: ??0CModeGuildmasterPowerUpHeal@NCreatureMode@@QAE@AAVCThing@@M@Z
// Naming (NF524, 2026-11-30; T1 order 1866, R522-7 rename inside the row-local model): the local CCharString(const char*, int) takes
//   long, the Ego_r.pdb / FableWin.pdb spelling ??0CCharString@@QAE@PBDJ@Z (0x0099EBF0) that rebuild/include/fable_string.h declares
//   (same width; no member, vfptr or layout change). The model's debt stays.
// Naming wave 18: the global stand-in g_FramesPerSecond_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Grade: RELOCATION_MATCH over the true extent 0x008DB030..0x008DB0D6 (166 bytes, ret 8; retry wave 2 sec4: the parked
//   source already matched once graded over the real length, no edit)
// Identity: proven; own RTTI 012685BC and exact PDB NCreatureMode ctor(CThing&,float); original GLOBAL CModeStandBase ctor00861E00 and nested CTCCreatureModeManager::CModeBase; CAnimFilterOfGroup vtable01267568/GroupCRC+112; POWER_UP literal, real CCRC::Calc004014A0; own FPS global01375550 descriptive existing name.
// Layout: generated mode header flattens original virtual base chain and uses donor vectors; local actual nested mode-base28/global stand-base104, Filter12/Timer4, vectors12 each. No CAnimFilterOfGroup/CAnimFilterBase headers; real virtual filter plus named Group/GroupCRC. Only CCharStringData first two fields accessed, remaining counted storage external.
// Classes: the shared CModeStandBase (declares its destructor 0x0073D860), CModeBase and CAnimFilterOfGroup; the row had its own copies of them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "stlport/fable_containers.h"
class CThingAICreature;
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
namespace NCreatureMode{class CModeGuildmasterPowerUpHeal:public CModeStandBase{
public:
    // slot 0: the implicit destructor, 0x00743510
    virtual unsigned long GetType() const;                                                     // slot 1  0x00742D80
    virtual void FrameUpdate();                                                                // slot 3  0x008DFFD0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00742D90
    virtual void OnActivate();                                                                 // slot 5  0x008DDD70
    virtual void OnDeactivate();                                                               // slot 6  0x008D69A0
CAnimFilterOfGroup Filter;long Timer;std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;std::vector<CIntelligentPointer<CThingAICreature> > Guards;CModeGuildmasterPowerUpHeal(CThing&,float);};CModeGuildmasterPowerUpHeal::CModeGuildmasterPowerUpHeal(CThing& thing,float seconds):CModeStandBase(thing),Filter("POWER_UP"){Timer=(long)(CMainGameComponent::GetConstantFPS()*seconds);}}
