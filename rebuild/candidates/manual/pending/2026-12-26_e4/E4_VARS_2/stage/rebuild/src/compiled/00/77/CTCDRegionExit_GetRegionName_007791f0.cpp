// CTCDRegionExit::GetRegionName() const -- the name of the region holding the map the connected entrance stands in, or the shared empty name when no entrance is connected
// Leaf: ?GetRegionName@CTCDRegionExit@@QBEABVCCharString@@XZ
// Name fix (2026-11-19, Account B request, hand3c2 b2 audit): 0x007791F0 is CTCDRegionExit::GetRegionName; its byte-identical twin
//   0x007792D0 is GetNameOfRegionConnectingTo (Ego_r / FableWin TU order: GetRegionName index 4, GetDisplayName 5,
//   GetNameOfRegionConnectingTo 6). No landed caller (exe scan); B's 0x0064DD9A calls it at 0x0064DE3A.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Retail 0x007791F0, 97 bytes (plain `ret`). Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50
// (called twice: the null test, then the position), CTCBase's world-map accessor @ 0x00686D20
// (`[g_pMainGameComponent]+0x28`; manifest "CViewBase::GetDisplayEngine" is propagated), CThing::
// GetPos @ 0x004C73D0, the world map's virtual slot 16 (+0x40, map number at a position),
// CWorldMap::GetRegionNumberMapIsIn(long) @ 0x004FC190, CWorldMap::GetRegion(long) @ 0x004FC180
// (0x58-byte regions, Name at +0x18 in retail). The null result is the shared empty name 0x013BD804.
// Layout = Ego_r.pdb CTCDRegionExit: PEntranceConnectedTo (CIntelligentPointer<CThing>, pack 1) +0x2a.
// Shape: same body as the landed CTCActionUseScriptedHook::GetRegionEntranceName (0x00729C50): the first
// world-map fetch is a named local (its vtable is loaded before the argument), the two outer calls fetch
// the map again each time; the pointer member's address stays in ebx for both GetPItem calls.
class CBaseObject;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING      // 0x013BD804
#include "engine/CThing.h"


#pragma pack(push, 1)
struct CBaseIntelligentPointer {
    virtual void v00();
    CBaseObject* m_pItem;                      // +0x04
    CBaseObject* GetPItem() const;             // 0x00A01B50
};

struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
    CThing* operator->() const { return (CThing*)GetPItem(); }
};
#pragma pack(pop)

class CRegion { public:
    unsigned char _vectors[0x18];              // +0x00 Maps, VisMaps (12-byte retail vectors)
    CCharString Name;                          // +0x18
};

class CWorldMap { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long GetMapNumberAtPosition(const C3DVector& position) const;   // slot 16 (+0x40)
    long GetRegionNumberMapIsIn(long mapNumber) const;   // 0x004FC190
    const CRegion& GetRegion(long region) const;         // 0x004FC180
};

class CTCBase { public:                               // engine/CTCBase.h layout, modelled polymorphic
    virtual void v00();
    CThing* ParentThing;                       // +0x04
    bool    ToBeRemoved;                       // +0x08
    bool    IsInGlobalUpdateTCs;               // +0x09
protected:
    const CWorldMap& PeekWorldMap() const;   // 0x00686D20
};

#pragma pack(push, 1)
class CTCDRegionExit : public CTCBase { public:
    bool                Active;                             // +0x0c
    bool                InLetterBoxMode;                    // +0x0d
    bool                WaitingForConfirmation;             // +0x0e
    bool                WaitingForActivationOrPlayerToLeave;// +0x0f
    bool                WaitingForPlayerToLeaveMessageArea; // +0x10
    unsigned char       _pad11[3];
    float               Radius;                             // +0x14
    float               MessageRadius;                      // +0x18
    unsigned char       _pad1c[4];
    unsigned __int64    EntranceConnectedToUID;             // +0x20
    bool                ReversedOnMiniMap;                  // +0x28
    bool                HiddenOnMiniMap;                    // +0x29
    CIntelligentPointer PEntranceConnectedTo;               // +0x2a
    const CCharString& GetRegionName() const;
};
#pragma pack(pop)

const CCharString& CTCDRegionExit::GetRegionName() const
{
    if (PEntranceConnectedTo.GetPItem())
    {
        const CWorldMap& worldMap = PeekWorldMap();
        long mapNumber = worldMap.GetMapNumberAtPosition(PEntranceConnectedTo->GetPos());
        return PeekWorldMap().GetRegion(PeekWorldMap().GetRegionNumberMapIsIn(mapNumber)).Name;
    }
    return CCharString::NullString;
}