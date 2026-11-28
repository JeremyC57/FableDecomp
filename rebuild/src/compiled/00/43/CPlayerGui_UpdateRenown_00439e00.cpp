// Naming wave 35c (queue land0411j 0x00437AE0): calls CPlayerGui::UpdateStat under its Ego_r.pdb spelling ?UpdateStat@CPlayerGui@@ABEXMMMMMAAVCStatBase@NPlayerGui@@@Z (private const, the stat by reference to NPlayerGui::CStatBase). Also calls 0x00487B70 as CPlayer::GetPPlayerCharacterThing() const (Ego_r.pdb ?GetPPlayerCharacterThing@CPlayer@@QBEPAVCThing@@XZ; was GetPlayerCharacter).
// Leaf: ?UpdateRenown@CPlayerGui@@AAEXXZ
// CPlayerGui::UpdateRenown() -- feed the pending renown of the stat-updates display into the renown stat bar: once the bar is initialised, animate it (step count from the bar's value change) and advance its update counter; otherwise snap the bar to the pending value; finally clear the pending amount when the bar reports mode 1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00439E00, length 278 bytes, plain `ret`.
// Callees: CPlayerManager::GetMainPlayer 0x00449970 (PlayerManager +0x08), CPlayer::GetPPlayerCharacterThing() const 0x00487B70,
// __ftol2 0x00BFEA70, PeekGuiDef 0x00438570 (the lazily built GUI definition, x2), CPlayerGui::UpdateStat(float, float,
// float, float, float, NPlayerGui::CStatBase&) const 0x00437AE0. Floats 0.2f 0x012305A0, 0.5f 0x0122F59C, 0.01f as an immediate.
// Layout (retail; engine/CPlayerGui.h is 8 bytes high after the narrower CSubtitleRenderer and 4 per vector):
// PDrawStatUpdates +0x1a8 (pending renown +0x28), PRenown (CStatBar) +0x2d4; Ego_r.pdb CStatBase ValueInitialised +8,
// CurrentValue +0xc, OldValue +0x10, LastOldValue +0x14, GuiMode +0x28 (retail 12-byte vectors: the bar's update counter
// +0x48, its previous value +0x4c); the GUI def's renown bar colours +0x4e8/+0x4ec.
// Shape: the dead-bit test uses the constant 1 held in ebx (also the minimum step, true and the mode compare); the
// pending amount is a named local homed in a frame word for the fild; each snap store re-reads PRenown.
class CPlayerGuiDef { public:
    unsigned char _pad000[0x4e8];
    float         RenownBarValueA;                     // +0x4e8
    float         RenownBarValueB;                     // +0x4ec
};
                   // 0x00438570

extern "C" long __cdecl _ftol2(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

#include "engine/CThing.h"
class CPlayer { public:
    CThing* GetPPlayerCharacterThing() const;                    // 0x00487B70
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
namespace NPlayerGui {
class CStatBase { public:                            // Ego_r.pdb NPlayerGui::CStatBase
    void*          __vftable;                          // +0x00
    CPlayerGuiDef* GuiDef;                             // +0x04
    bool           ValueInitialised;                   // +0x08
    float          CurrentValue;                       // +0x0c
    float          OldValue;                           // +0x10
    float          LastOldValue;                       // +0x14
    float          RecentMaxValue;                     // +0x18
    float          OldRecentMaxValue;                  // +0x1c
    unsigned long  FrameCurrentValueLastMoved;         // +0x20
    unsigned long  FrameFullyOpenedOn;                 // +0x24
    long           GuiMode;                            // +0x28
    float          FadeInTimer;                        // +0x2c
    unsigned char  _vectors[0x18];                     // PrimitiveHandles, Effects
    long           UpdateCount;                        // +0x48
    long           PreviousUpdateCount;                // +0x4c
    float GetValueChange() const { return (float)fabs(OldValue - CurrentValue); }
};
}
struct CDrawStatUpdates {
    unsigned char _pad00[0x28];
    long          PendingRenown;                       // +0x28
};

// Naming (NF481 gen): 0x00438570 ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ (was ?PeekGuiDef@@YAPAVCPlayerGuiDef@@XZ, STATIC)
class CPlayerGui { public:
    unsigned char     _pad000[8];
    CPlayerManager*   PlayerManager;                   // +0x08
    unsigned char     _pad00c[0x19c];
    CDrawStatUpdates* PDrawStatUpdates;                // +0x1a8 (CCountedPointer::Data)
    unsigned char     _pad1ac[0x128];
    NPlayerGui::CStatBase* PRenown;                       // +0x2d4 (CCountedPointer<CStatBar>::Data)
    private:
    void UpdateRenown();
    public:
private:
    void UpdateStat(float value, float speed, float steps, float a, float b, NPlayerGui::CStatBase& stat) const;   // 0x00437AE0
public: static CPlayerGuiDef const & __fastcall PeekGuiDef(void);  /* NF481: PDB member added to the row's model */ };

void CPlayerGui::UpdateRenown()
{
    CThing* character = PlayerManager->GetMainPlayer().GetPPlayerCharacterThing();
    if (character == 0 || character->IsDead())
        return;
    long pending = PDrawStatUpdates->PendingRenown;
    NPlayerGui::CStatBase* const& renown = PRenown;
    if (renown->ValueInitialised) {
        long steps = (long)((PRenown->GetValueChange() - 0.2f) * 0.5f);
        if (steps < 1)
            steps = 1;
        UpdateStat((float)pending, 0.01f, (float)steps, const_cast<CPlayerGuiDef *>(&CPlayerGui::PeekGuiDef())->RenownBarValueA, const_cast<CPlayerGuiDef *>(&CPlayerGui::PeekGuiDef())->RenownBarValueB, *renown);
        PRenown->PreviousUpdateCount = PRenown->UpdateCount;
        ++PRenown->UpdateCount;
    } else {
        float value = (float)pending;
        PRenown->CurrentValue = value;
        PRenown->OldValue = value;
        PRenown->LastOldValue = value;
        PRenown->ValueInitialised = true;
    }
    if (pending > 0 && PRenown->GuiMode == 1) {
        PDrawStatUpdates->PendingRenown = 0;
        PRenown->ValueInitialised = false;
    }
}