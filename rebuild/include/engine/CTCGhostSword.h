#ifndef FABLE_ENGINE_CTCGHOSTSWORD_H
#define FABLE_ENGINE_CTCGHOSTSWORD_H
// NEW (chunk 1012, row 0x008A8260 CGameScriptInterface::GetHeroSummonedCreaturesList). Without the opt-in the header only names the class.
#ifdef FABLE_RETAIL_CTCGHOSTSWORD
// Retail opt-in: RTTI .?AVCTCGhostSword@@ : CTCBase (needs FABLE_RETAIL_CTCBASE, forced below). FableWin.pdb
// ?StatGetInterfaceType@CTCGhostSword@@SI?AW4ETCInterfaceType@@XZ (inline: TC 154 = TCI_GHOST_SWORD, `mov [esp+14h],9Ah` at 0x008A835D)
// and ?GetSummonedCreatures@CTCGhostSword@@QBE?AV?$vector@V?$CIntelligentPointer@VCThingAICreature@@@@...@std@@XZ, inline in retail:
// the caller's local copy-constructed from the member (vector copy 0x008AC540 called with [comp+10h], 0x008A837F..0x008A8387).
// Members from Ego_r.pdb CTCGhostSword: PDef +0x0C, Minions +0x10 (retail agrees at +0x10). The members after Minions are not
// modelled (pointer use only). Needs the includer's std::vector (stlport/fable_containers.h).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#endif
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
class CSpecialAbilitiesGhostSwordDef; class CThingAICreature;
#ifdef FABLE_RETAIL_GHOST_SWORD_ADD_PASS27
namespace std {
template<> void vector<CIntelligentPointer<CThing> >::push_back(const CIntelligentPointer<CThing>&);
template<> void vector<CIntelligentPointer<CThingAICreature> >::push_back(const CIntelligentPointer<CThingAICreature>&);
}
#endif
#ifdef FABLE_RETAIL_VT_CTCGHOSTSWORD
class CCharString; enum ETCInterfaceType;
#endif
class CTCGhostSword : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCGHOSTSWORD
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCGhostSword(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCGhostSword();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static bool FABLE_FASTCALL IsThingGhostSword(const CThing*);
#endif
public:
#ifdef FABLE_RETAIL_CTCGHOSTSWORD_FRAME
    // Retail opt-in (Codex pass18): original Ego_r30739 public methods, native vtable126e494 slot9.
#ifndef FABLE_RETAIL_VT_CTCGHOSTSWORD
    virtual void FrameUpdate();
#endif
    void UpdateGhostSwordParticleEffects();
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_GHOST_SWORD; }
#ifdef FABLE_RETAIL_GHOST_SWORD_FIXTURE_PASS27
#ifndef FABLE_RETAIL_VT_CTCGHOSTSWORD
    CTCGhostSword(CThing&);
#endif
#endif
    std::vector<CIntelligentPointer<CThingAICreature> > GetSummonedCreatures() const { return Minions; }
#ifdef FABLE_RETAIL_CTCGHOSTSWORD_CAST_SETTERS
    // Opt-in (row 0x008B9970): members of FableWin.pdb that retail expands there. Needs FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN and _COPY. No layout change.
public:
    void SetAICast(long level);                                          // 0x007C5440
    void SetPItemRemoved(CIntelligentPointer<CThing> item) { PItemRemoved = item; }
#endif
private:
#ifdef FABLE_RETAIL_GHOST_SWORD_ADD_PASS27
    void AddSword(const C3DVector&);
#endif
    CDefPointer<const CSpecialAbilitiesGhostSwordDef>   PDef;            // +0x0c
    std::vector<CIntelligentPointer<CThingAICreature> > Minions;         // +0x10
#ifdef FABLE_RETAIL_CTCGHOSTSWORD_FRAME
    // Original30739 fields, native dtor007c5660 and FrameUpdate offsets with12-byte STLport vectors.
    std::vector<CIntelligentPointer<CThing> > MinionEffects; // +1c
    long MinionAliveTimer; // +28
    long FadeInTimer; // +2c
    std::vector<long> CurFadeInTimer; // +30
    long SpellLevel; // +3c
    CIntelligentPointer<CThing> PItemRemoved; // +40
    bool CutSceneCancelled; // +48
#endif
#ifdef FABLE_RETAIL_CTCGHOSTSWORD_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCGHOSTSWORD
    virtual bool HasFrameUpdate() const;  // slot 8, 0x007C66A0
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCGHOSTSWORD
    virtual void OnKill();  // slot 14, 0x007C5460
#endif
public:
#endif
};
#ifdef FABLE_RETAIL_CTCGHOSTSWORD_FRAME
FABLE_STATIC_ASSERT_AT(65, sizeof(CTCGhostSword)==0x4c);
#endif
#else
class CTCGhostSword;
#endif
#endif // FABLE_ENGINE_CTCGHOSTSWORD_H
