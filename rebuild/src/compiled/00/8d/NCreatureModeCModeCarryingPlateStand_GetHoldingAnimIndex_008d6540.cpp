// NCreatureMode::CModeCarryingPlateStand::GetHoldingAnimIndex() const -- the bank index of the creature's "ST_HOLDING_PLATE" animation
// Leaf: ?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6540, 51 bytes (+ int3 padding), `ret`; vtable 0x01267AA0 slot 12.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("ST_HOLDING_PLATE" @ 0x0128565C),
//   CThingCreatureBase::GetAnimFromName(const CCharString&, long) @ 0x00662A00, ~CCharString @ 0x0099EAE0.
// Name: FableWin.pdb `?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ` (protected const virtual; the
//   CModeCarryingWeaponStand override @ 0x008E3600 returns -1).
// Layout: CModeBase ParentThing +0x04; CAnimationEntry (Ego_r.pdb, 0x10) BankIndex +0.
// Shape: the literal's CCharString temporary is built before the `0` push (a literal bound to a const CCharString&
//   parameter is converted before the other arguments); ParentThing is a named local
//   read into esi before the conversion call (the direct member form keeps `this` in esi and reloads it after), and the
//   index survives the temporary's dtor in esi.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
};

class CAnimationEntry { public:                   // Ego_r.pdb CAnimationEntry (0x10)
    long BankIndex;                        // +0
    unsigned char _rest[0xc];              // AnimName, GroupName, Components
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662A00 ?GetAnimFromName@CThingCreatureBase@@QBEABVCAnimationEntry@@ABVCCharString@@J@Z (was ?GetAnimFromName@CThingCreatureBase@@QAEPAVCAnimationEntry@@ABVCCharString@@J@Z)
class CThingCreatureBase { public:
    CAnimationEntry const& GetAnimFromName(CCharString const&, long) const;   // 0x00662A00
};

struct CModeBase {                         // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThingCreatureBase* ParentThing;       // +0x04
    unsigned char       _body[0x14];
};

namespace NCreatureMode {
struct CModeCarryingPlateStand : CModeBase {   // vtable 0x01267AA0
    protected:
    virtual long GetHoldingAnimIndex() const;
    public:
};
}

long NCreatureMode::CModeCarryingPlateStand::GetHoldingAnimIndex() const
{
    CThingCreatureBase* creature = ParentThing;
    return (&creature->GetAnimFromName("ST_HOLDING_PLATE", 0))->BankIndex;
}