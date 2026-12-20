// Leaf: ??4CHitLocationDef@@QAEAAV0@ABV0@@Z
// CHitLocationDef::operator=(const CHitLocationDef&) -- memberwise copy: CParentDefClassBase part, the shared physical-primitive counted pointer, armour, the five hit-response actions, effects, flags and priority; returns *this
#include "fable_compiler.h"
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00461ACD, length 143 bytes.
// Pragma: #pragma optimize("s", on) -- the def module is size-optimised (every copy goes through eax/al).
// Callees: CParentDefClassBase::operator= @ 0x00431ED0,
//          CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::ShareData(T*, CCPPointerInfo*) @ 0x00461B5C (landed).
// Identity: the catalog label "CParentDefClassBase::operator=" is propagated. Slot 19 (Copy) of
// CHitLocationDef's vtable 0x01234B54 is the 5-byte `jmp 0x00461ACD` right before this body; PDB members
// +0x40..+0x7c sit at retail +0x3c..+0x78 (retail base 0x39 bytes).
// Shape: CPhysicalPrimitiveInit is one CCountedPointer (Data, Info); its assignment is the inline
// `ShareData(other.Data, other.Info)` -- the two words pushed straight from the source (info first,
// arguments right to left). The init record and the pointer need __forceinline operator=s (the header's EXPAND_ASSIGN opt-in for the pointer): the implicit one is
// emitted out of line because its member has a user assignment, and a size TU out-lines plain inline ones. Enums/longs are dword moves, bools byte moves, in declaration order.
#pragma pack(push, 1)
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#pragma pack(pop)

// The counted pointer is the shared engine/CCountedPointer.h instance CCountedPointer<NHitLocations::CPhysicalPrimitiveBase> (8 bytes):
//   ShareData is declared only (the row 0x00461B5C, FableWin.pdb name), operator= is the forceinline EXPAND_ASSIGN form.
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33
#include "engine/CCountedPointer.h"
namespace NHitLocations { class CPhysicalPrimitiveBase; }

class CPhysicalPrimitiveInit { public:         // 8 bytes
    CCountedPointer<NHitLocations::CPhysicalPrimitiveBase> PPrimitive;
    FABLE_FORCEINLINE CPhysicalPrimitiveInit& operator=(const CPhysicalPrimitiveInit& other)
    {
        PPrimitive = other.PPrimitive;
        return *this;
    }
};

class CHitLocationDef : public CParentDefClassBase { public:  // vtable 0x01234B54
    CPhysicalPrimitiveInit PhysicalPrimitive;   // +0x3c
    long Armour;                                // +0x44
    long HitResponseAction;                     // +0x48 EActionRegisteredType
    long HitResponseToEpicSpellsAction;         // +0x4c
    long HitKnockdownAction;                    // +0x50
    long HitKnockdownDeathAction;               // +0x54
    long BlockResponseAction;                   // +0x58
    long HitDamageEffect;                       // +0x5c
    long HitBlockedEffect;                      // +0x60
    long VulnerableEffect;                      // +0x64
    long Flags;                                 // +0x68 EHitLocationFlags
    bool PlayGetHitResponse;                    // +0x6c
    bool DecapitateOnHit;                       // +0x6d
    bool DefendableAgainstShots;                // +0x6e
    bool DefendableAgainstMelee;                // +0x6f
    long Priority;                              // +0x70
    bool Default;                               // +0x74
    bool EnableOnCreate;                        // +0x75
    long HitLocationCodelet;                    // +0x78 EHitLocationCodelet
    CHitLocationDef& operator=(const CHitLocationDef& other);
};

CHitLocationDef& CHitLocationDef::operator=(const CHitLocationDef& other)
{
    CParentDefClassBase::operator=(other);
    PhysicalPrimitive = other.PhysicalPrimitive;
    Armour = other.Armour;
    HitResponseAction = other.HitResponseAction;
    HitResponseToEpicSpellsAction = other.HitResponseToEpicSpellsAction;
    HitKnockdownAction = other.HitKnockdownAction;
    HitKnockdownDeathAction = other.HitKnockdownDeathAction;
    BlockResponseAction = other.BlockResponseAction;
    HitDamageEffect = other.HitDamageEffect;
    HitBlockedEffect = other.HitBlockedEffect;
    VulnerableEffect = other.VulnerableEffect;
    Flags = other.Flags;
    PlayGetHitResponse = other.PlayGetHitResponse;
    DecapitateOnHit = other.DecapitateOnHit;
    DefendableAgainstShots = other.DefendableAgainstShots;
    DefendableAgainstMelee = other.DefendableAgainstMelee;
    Priority = other.Priority;
    Default = other.Default;
    EnableOnCreate = other.EnableOnCreate;
    HitLocationCodelet = other.HitLocationCodelet;
    return *this;
}