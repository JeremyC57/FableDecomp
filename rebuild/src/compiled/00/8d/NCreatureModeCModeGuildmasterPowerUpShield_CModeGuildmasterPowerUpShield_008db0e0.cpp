// NCreatureMode::CModeGuildmasterPowerUpShield::CModeGuildmasterPowerUpShield(CThing& thing,float seconds) -- initialise the power-up filter, empty effect lists and duration.
// Leaf: ??0CModeGuildmasterPowerUpShield@NCreatureMode@@QAE@AAVCThing@@M@Z
// Naming wave 18: the global stand-in g_FramesPerSecond_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Identity: proven; own RTTI 012685F0 and exact PDB NCreatureMode ctor(CThing&,float); original GLOBAL CModeStandBase ctor00861E00 and nested CTCCreatureModeManager::CModeBase; CAnimFilterOfGroup vtable01267568/GroupCRC+112; POWER_UP literal, real CCRC::Calc004014A0; own FPS global01375550 descriptive existing name.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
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
namespace NCreatureMode{class CModeGuildmasterPowerUpShield:public CModeStandBase{
public:
    // slot 0: the implicit destructor, 0x007435E0
    virtual unsigned long GetType() const;                                                     // slot 1  0x00742E40
    virtual void FrameUpdate();                                                                // slot 3  0x008E20F0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00742E50
    virtual void OnActivate();                                                                 // slot 5  0x008E0060
    virtual void OnDeactivate();                                                               // slot 6  0x008D7A90
CAnimFilterOfGroup Filter;long Timer;std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;std::vector<CIntelligentPointer<CThingAICreature> > Guards;CModeGuildmasterPowerUpShield(CThing&,float);};CModeGuildmasterPowerUpShield::CModeGuildmasterPowerUpShield(CThing& thing,float seconds):CModeStandBase(thing),Filter("POWER_UP"){Timer=(long)(CMainGameComponent::GetConstantFPS()*seconds);}}
