// CTCOverheadDisplay::FrameUpdate() -- age the damage, repair and renown values shown over the thing by one frame and erase the expired ones
// Leaf: ?FrameUpdate@CTCOverheadDisplay@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B7A70, 226 bytes, thiscall, slot 9 of the class table 0x0126DA94 (RTTI .?AVCTCOverheadDisplay@@).
// Name: Ego_r.pdb and FableWin.pdb. Members: Ego_r.pdb, at retail's offsets (engine/CTCOverheadDisplay.h).
// Callees: free 0x00BFEA14 (the erased list node). Data: 0x013BAE68, the number of frames that a value stays on the screen. Retail keeps it in an anonymous namespace
//   (VALUE_DISPLAY_DURATION, see 0x0121F220), so no other unit can name it; the name used here is made up and shared with 0x007B7C30.
// Shape: `--value->first` stands inside the comparison: retail converts the new count from the stack before it stores it in the node.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CTCOverheadDisplay.h"
extern float g_OverheadValueExpiryFrames;               // 0x013BAE68

typedef std::list<std::pair<long, float> > CValueList;

void CTCOverheadDisplay::FrameUpdate()
{
    CValueList::iterator value = DamageValues.begin();
    while (value != DamageValues.end()) {
        if ((float)--value->first <= -g_OverheadValueExpiryFrames)
            value = DamageValues.erase(value);
        else
            ++value;
    }
    value = RepairValues.begin();
    while (value != RepairValues.end()) {
        if ((float)--value->first <= -g_OverheadValueExpiryFrames)
            value = RepairValues.erase(value);
        else
            ++value;
    }
    value = RenownValues.begin();
    while (value != RenownValues.end()) {
        if ((float)--value->first <= -g_OverheadValueExpiryFrames)
            value = RenownValues.erase(value);
        else
            ++value;
    }
}
