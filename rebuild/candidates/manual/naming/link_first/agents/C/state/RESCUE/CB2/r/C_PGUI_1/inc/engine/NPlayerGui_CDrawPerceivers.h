#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWPERCEIVERS_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWPERCEIVERS_H
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CIntelligentPointer.h"

class CEnginePrimitivePrepareInfo;
class CThing;
// Ego_r.pdb member types; neither enumeration is in a mangled name or another header, and only their 4-byte size matters here.
enum EPerceivedState;
enum EPerceivedAllegiance;
namespace NPlayerGui {

// HP21 (2026-11-30, new header, add-only): Ego_r.pdb CDrawPerceivers (struct_layouts_egor.tsv, 76 bytes: the 44-byte CDrawBase
// subobject, then the six fields below). Retail is 0x40 (`new (0x40) CDrawPerceivers` in CPlayerGui::CPlayerGui 0x0043B570): CDrawBase is
// 0x28 (its STLport vector 4 bytes smaller), and the STLport list is the one sentinel-node pointer (0x0C in the PDB). Field order Ego_r's;
// the landed ~CDrawPerceivers 0x00441C20 compiles raw-equal on this header (Things at +0x3C), so State +0x28, Allegiance +0x2C,
// FrameInterp +0x30, ThrobScale +0x34, ThingCount +0x38, Things +0x3C. Ctor, Draw, AddPerceivingThing, RemovePerceivingThing: Ego_r.pdb / FableWin.pdb names (the landed
// CPlayerGui::AddPerceivingThing 0x004378F0 / RemovePerceivingThing 0x00437900 call the last two).
class CDrawPerceivers : public CDrawBase {
public:
    CDrawPerceivers(CPlayerGui&, std::vector<CDrawBase*>&);             // 0x0064ED06
    void Draw(const CEnginePrimitivePrepareInfo& info);
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT   // kit C_PGUI_1, row 0x0043A080: public in Ego_r.pdb and FableWin.pdb; declaration only
    void Update();                                                       // 0x0064A1AE
#endif
#ifdef FABLE_RETAIL_TRAP_PERCEIVED_THINGS_PASS32
    // Ego_r 0068E5F4 and FableWin 020E67B6 both take the output vector by reference.
    void GetPerceivedThings(std::vector<const CThing*>& things);
#endif
    void AddPerceivingThing(CThing& thing);                              // 0x0064A2DB
    void RemovePerceivingThing(CThing& thing);                           // 0x0064639C
private:
    EPerceivedState State;
    EPerceivedAllegiance Allegiance;
    float FrameInterp;
    float ThrobScale;
    long ThingCount;
    std::list<CIntelligentPointer<const CThing> > Things;
};
}

FABLE_STATIC_ASSERT_AT(35, sizeof(NPlayerGui::CDrawPerceivers) == 0x40);
#endif
