// CTCWound::~CTCWound() -- deletes the decals of every wound that is left, from the last to the first, then the list
// Leaf: ??1CTCWound@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00757680, 217 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCTextureDecal::DeleteDecal 0x0070A430, free 0x00BFEA14, CTCBase::~CTCBase 0x00686830.
// Class table: 0x012698B4.
// Unit: the file also has 0x00759550, 0x007573C0, 0x00758B00, as in Fable.exe.
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCTEXTUREDECAL
#define FABLE_RETAIL_CTCWOUND_CWOUND
#define FABLE_RETAIL_VT_CTCWOUND
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCTextureDecal.h"
#include "engine/CTCWound.h"

// 0x007573C0
void CTCWound::CWound::Kill(CTCTextureDecal& decals)
{
    if (WoundTextureDecalEntryID) {
        decals.DeleteDecal(WoundTextureDecalEntryID);
        WoundTextureDecalEntryID = 0;
    }
    if (WoundBumpDecalEntryID) {
        decals.DeleteDecal(WoundBumpDecalEntryID);
        WoundBumpDecalEntryID = 0;
    }
    if (ScarTextureDecalEntryID) {
        decals.DeleteDecal(ScarTextureDecalEntryID);
        ScarTextureDecalEntryID = 0;
    }
    if (ScarBumpDecalEntryID) {
        decals.DeleteDecal(ScarBumpDecalEntryID);
        ScarBumpDecalEntryID = 0;
    }
}

// 0x00757680
CTCWound::~CTCWound()
{
    CTCTextureDecal* decal;
    if (ParentThing->GetTC(TCI_TEXTURE_DECAL, &decal)) {
        while (!Wounds.empty()) {
            Wounds.back().Kill(*decal);
            Wounds.pop_back();
        }
    }
}
