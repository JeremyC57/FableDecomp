// CTCCreatureGenerator::OnCreate() -- fetches the generator def from the parent thing's def class; with a def, the random effect / sound countdowns are set to its intervals in frames; the activation frame starts one self-trigger reset interval in the past; the parent thing becomes level-persistent
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Leaf: ?OnCreate@CTCCreatureGenerator@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00749EA0, length 95 bytes.
// Callees: CDefClassBase::GetSubDef<CCreatureGeneratorDef>(CDefPointer<CCreatureGeneratorDef const>&) @
// 0x0074D160 (landed). Global: the frame-rate long @ 0x01375550 (15).
// Layout: engine/CTCCreatureGenerator.h (Ego_r.pdb) is 0x10 bytes high from GenParams and 0x1c from PDef
// on (retail CArray 0xc, STLport list 4, vectors 12), so the model is local: GenParams +0x28
// (SelfTriggerResetInterval at +0xc of it), ActivationFrame +0x58, PDef +0x8c, FramesUntilRandomEffect
// +0x98, FramesUntilRandomSoundEffect +0x9c. CCreatureGeneratorDef: SecondsBetweenEffects +0x38,
// SecondsBetweenSoundEffects +0x3c (Ego_r.pdb less 4: the retail vector before them is 12 bytes). CThing
// (retail, 0x10 below the PDB): the def class +0x70, the second flag bitfield byte +0x92 (PDB +0xa2:
// DeletedOnOwnerLevelOutOfScope, Drawable, Dying, ForceFrameUpdate, LevelPersistent = bit 4, ...).
// Shape: the def pointer's address stays in edi from the call's push to the null test; seconds * rate is
// `mov reg,[def+n] ; imul reg,[rate]`; the negated activation frame is `imul ; neg`; LevelPersistent is a
// one-bit bitfield set (`mov al ; or al,10h ; mov`), the parent thing re-read into esi.
// Naming (wfr3 C26): the sub-def call is the member template declared in engine/CDefClassBase.h (declaration only;
//   CDefClassBase_GetSubDef.h is not included, so the call stays out of line) on the shared engine/CDefPointer.h handle:
//   ??$GetSubDef@VCCreatureGeneratorDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureGeneratorDef@@@@@Z, the target's own self
//   (was the stand-in ?GetSubDef@CDefClassBase@@QAE_NAAUCDefPointer_CreatureGeneratorDef@@@Z over row-local CDefClassBase / CDefPointer /
//   CCreatureGeneratorDef models). CCreatureGeneratorDef comes from engine/CCreatureGeneratorDef.h (SecondsBetweenEffects +0x38,
//   SecondsBetweenSoundEffects +0x3c behind the 12-byte retail vector, as the row-local model had them).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCreatureGeneratorDef.h"

class CThing { public:
    unsigned char  _pad0[0x70];
    CDefClassBase* DefClass;                                // +0x70
    unsigned char  _pad74[0x1e];
    unsigned char  DeletedOnOwnerLevelOutOfScope : 1;       // +0x92 bit 0
    unsigned char  Drawable                      : 1;
    unsigned char  Dying                         : 1;
    unsigned char  ForceFrameUpdate              : 1;
    unsigned char  LevelPersistent               : 1;       // bit 4
    unsigned char  GameStatePersisted            : 1;
    unsigned char  PersistOnUnloadWhenInLimbo    : 1;
    unsigned char  PausedDuringCutscenes         : 1;
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCCreatureGenerator stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCCreatureGenerator : public CTCBase  {
    unsigned char _pad_0xc[0x34 - 0xc];   // NF484: the derived model's bytes from the end of its bases
 public:
    long                             SelfTriggerResetInterval;   // +0x34 GenParams.SelfTriggerResetInterval
    unsigned char                    _pad38[0x20];          // +0x38
    long                             ActivationFrame;       // +0x58
    unsigned char                    _pad5c[0x30];          // +0x5c
    CDefPointer<const CCreatureGeneratorDef> PDef;          // +0x8c
    unsigned char                    PRandomParticle[8];    // +0x90 CIntelligentPointer<CThing>
    long                             FramesUntilRandomEffect;        // +0x98
    long                             FramesUntilRandomSoundEffect;   // +0x9c
    void OnCreate();
};

void CTCCreatureGenerator::OnCreate()
{
    ParentThing->DefClass->GetSubDef(&PDef);
    if (!PDef.IsNull()) {
        FramesUntilRandomEffect = PDef->SecondsBetweenEffects * CMainGameComponent::GetConstantFPS();
        FramesUntilRandomSoundEffect = PDef->SecondsBetweenSoundEffects * CMainGameComponent::GetConstantFPS();
    }
    ActivationFrame = -(SelfTriggerResetInterval * CMainGameComponent::GetConstantFPS());
    ParentThing->LevelPersistent = 1;
}