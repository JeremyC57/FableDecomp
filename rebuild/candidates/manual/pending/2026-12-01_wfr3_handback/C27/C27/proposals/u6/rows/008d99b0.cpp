// SW2 sweep (advisor/008d99b0/probe/z3.cpp), on RST2's best.cpp (target as C3DVector(0,0,rise) + StartPos; the copied def; release duplicated by hand on both exits).
// NCreatureMode::CModeJackOfBladesDeath::FrameUpdate() -- Jack of Blades' death rise: freeze the body's physics, lift it from the start position towards start + rise height over the death duration, and when the time is up remove the death mode (0x35)
// Leaf: ?FrameUpdate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_GameFramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D99B0, length 326 bytes (padded to 336), `ret`.
// Callees: CDefClassBase::GetSubDef<CJackOfBladesBattleDef> @ 0x008C33E0 (on the creature's def +0x70; manifest instantiation
//   name "CAICreatureWillPowerIndicatorDef" is a byte twin), the physics object's (+0x60) virtual slots 38 (+0x98, enable) and 30 (+0x78,
//   SetPosition), __ftol2 @ 0x00BFEA70, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, CTCCreatureModeManager 0x31),
//   CTCCreatureModeManager::RemoveMode @ 0x0073ABA0, the sub-def's virtual slot 1 (destroy on the last release).
// Globals: game frames per second (long) @ 0x01375550.
// Layout: PDB CModeJackOfBladesDeath (0x84) = retail: CModeStandBase 0x68, StartPos +0x74, Timer +0x80; the death sub-def's
//   duration (seconds) +0x60 and rise height +0x64.
// Shape: as the landed CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush 0x00972340: the sub-def pointer is a zero-initialised
//   local filled by GetSubDef(&def) and released by hand (no null test) on both exits; the position is the lerp
//   (target - start) * t + start with t = Timer / (long)(fps * duration); the mode manager pointer is zero-initialised and the
//   GetInterface result is not tested.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/C3DVector.h"

// Naming (wfr3 C27): the sub-def call is the member template's header body (engine/CDefClassBase_GetSubDef.h, out of line under
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE as the landed 0x00973DC0) on the
//   PDB def class engine/CJackOfBladesBattleDef.h: ??$GetSubDef@VCJackOfBladesBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCJackOfBladesBattleDef@@@@@Z,
//   the target 0x008C33E0's own self (was the stand-in ?GetSubDef@CDefClassBase@@QAE_NPAPAUCJackOfBladesDeathDef@@@Z over a same-TU
//   stand-in body and a made-up CJackOfBladesDeathDef). The def reads at +0x60 / +0x64 are CJackOfBladesBattleDef::DeathScreamTime /
//   DeathHeight (Ego_r.pdb +0x64 / +0x68 less the 4-byte smaller retail base). The pointer local is the CDefPointer's single Object
//   word, passed by a cast (the landed 0x0096F730 idiom), released by hand as before.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CJackOfBladesBattleDef.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CDefClassBase_GetSubDef.h"

struct CPhysicsObject {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void SetPosition(const C3DVector& position);   // slot 30 (+0x78)
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37();
    virtual void SetEnabled(bool enabled);      // slot 38 (+0x98)
};

class CTCCreatureModeManager { public:                 // interface type 0x31
    void RemoveMode(unsigned long mode);        // 0x0073ABA0
};

class CThing { public:
    unsigned char   _pad00[0x20];
    unsigned long   m_presentBits[9];           // +0x20 std::bitset of interface types
    CInterfaceMap   m_interfaces;               // +0x44
    unsigned char   _pad54[0xc];
    CPhysicsObject* PPhysics;                   // +0x60
    unsigned char   _pad64[0x0c];
    CDefClassBase*  PDef;                       // +0x70
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

struct CModeStandBase {                         // retail sizeof 0x68
    virtual void v00();
    CThing*       ParentThing;                  // +0x04
    unsigned char _body[0x60];
};

namespace NCreatureMode {

struct CModeJackOfBladesDeath : CModeStandBase {
    unsigned char Filter[0x0c];                 // +0x68 CAnimFilterOfGroup
    C3DVector     StartPos;                     // +0x74
    long          Timer;                        // +0x80
    virtual void FrameUpdate();
};

void CModeJackOfBladesDeath::FrameUpdate()
{
    const CJackOfBladesBattleDef* subDef = 0;
    ParentThing->PDef->GetSubDef((CDefPointer<const CJackOfBladesBattleDef>*)&subDef);
    const CJackOfBladesBattleDef* def = subDef;
    ParentThing->PPhysics->SetEnabled(false);
    float t = (float)Timer / (long)(CMainGameComponent::GetConstantFPS() * def->DeathScreamTime);
    C3DVector target = C3DVector(0.0f, 0.0f, def->DeathHeight) + StartPos;
    C3DVector position = (target - StartPos) * t + StartPos;
    ParentThing->PPhysics->SetPosition(position);
    if (++Timer > CMainGameComponent::GetConstantFPS() * def->DeathScreamTime) {
        CTCCreatureModeManager* modes = 0;
        ParentThing->GetInterface(&modes, 0x31);
        modes->RemoveMode(0x35);
        if (--def->IVRefCount == 0)
            def->Delete();
        return;
    }
    if (--def->IVRefCount == 0)
        def->Delete();
}

}