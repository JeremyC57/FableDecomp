#ifndef FABLE_LIBPK_CGRIDCURSOR_H
#define FABLE_LIBPK_CGRIDCURSOR_H
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"

// Middleware names are descriptive. GetCell's existing registered signature
// identifies CVector3 as the same three-coordinate record in both outputs.
struct CVector3 {
    C3DVector Coordinates;
    C2DVector GetXY() const;
#ifdef FABLE_RETAIL_CVECTOR3_GETMAGNITUDEANDNORMALISE
    float GetMagnitudeAndNormalise();                          // opt-in: 0x00C258D0; the zero vector stays as it is and gives 0
#endif
#ifdef FABLE_RETAIL_CGRIDCURSOR_LIFETIME
    CVector3() : Coordinates(0.0f, 0.0f, 0.0f) { }             // the zeroes are stored after the member before it: a constructor of its own
#endif
};
bool __fastcall operator==(const C2DVector& left, const C2DVector& right);

struct CGridCursorWorld;
class CRegionMap;
struct SRegionEntry;
struct CGridCellKey;
struct CSequenceTrack;
class CRegionSnapshot {
public:
    float CellSize;
    long Count;
    SRegionEntry* Entries;
    CRegionSnapshot(const CRegionMap& map);
    ~CRegionSnapshot();
    unsigned long GetCount() const;
    const C2DVector* GetCellOffset(unsigned long index) const;
    long GetCellFlag(unsigned long index) const;
};
#ifdef FABLE_RETAIL_CGRIDCURSOR_VISITORS                       // opt-in (rows 0x00C36DB0, 0x00C36E00, 0x00C36E50): the visitor's own class (libpk/CGridCursorVisitors.h)
#include "libpk/CResourceWorldVisitor.h"
typedef CResourceWorldVisitor CGridCursorVisitor;
#else
struct CGridCursorVisitor {
    virtual void Visit(void* item) = 0;
    virtual ~CGridCursorVisitor() {}
};
#endif
struct CGridCursorItems {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9();
    virtual void ForEach(CGridCursorVisitor* visitor);
    unsigned char Unrecovered04[0x2c];
};
#ifdef FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#include "libpk/CResourceLists.h"                              // CResourceWorldList
class CResourceRegistry;
#endif
struct CGridCursor {
#ifdef FABLE_RETAIL_CGRIDCURSOR_LIFETIME
    // Opt-in (rows 0x00C37130, 0x00C372C0): constructor, destructor and the item list with its class
    CGridCursor(CResourceRegistry* world, float cellSize);      // 0x00C372C0
    ~CGridCursor();                                            // 0x00C37130
#endif
#if defined(FABLE_RETAIL_CGRIDCURSOR_LIST_KEY) || defined(FABLE_RETAIL_CGRIDCURSOR_LIFETIME)
    const float& GetCellSize() const { return CellSize; }      // opt-in: the key of CGridCursorList (libpk/CGridCursorList.h)
#endif
#ifdef FABLE_RETAIL_CGRIDCURSOR_LIFETIME
    CResourceRegistry* World;              // +00, libpk/CResourceRegistry.h
#else
    CGridCursorWorld* World;               // +00
#endif
    float CellSize;                       // +04
    float Radius;                         // +08, maximum listener radius
    CRegionSnapshot* Cells;                // +0C, constructed by 00C46400
#ifdef FABLE_RETAIL_CGRIDCURSOR_LIFETIME
    CResourceWorldList Items;              // +10
#else
    CGridCursorItems Items;                // +10, collection dispatch through slot 10
#endif
    CVector3 CellOrigin;                   // +40
    bool RadiusDirty;                      // +4C
    CVector3 GetCell(CVector3* fraction) const;
    float GetMaxRadius();
    void UpdateRadius();
    void Restart();
#if defined(FABLE_RETAIL_CREGIONMAP_NODES) || defined(FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME)   // opt-in (kit C_PKLISTS_3)
    long CountCells(float radius);         // 00C36CF0: the cells that a sound of this range needs
#endif
    void Begin(CVector3* origin);
    void End();
    void UpdateCell(long rebuild);
    void PostFraction(CVector3* fraction);
    void Update(long force);
};
struct CGridListener {
    unsigned char Unrecovered00[8];
    CVector3 Position;
};
struct CGridListenerHolder {
#ifdef FABLE_RETAIL_AMBIENT_GAIN_PASS33
    unsigned char Unrecovered00[0x34];
    struct CAudioParamBlock* GainBlock;
#else
    unsigned char Unrecovered00[0x38];
#endif
#ifdef FABLE_RETAIL_AMBIENT_EVENT_MANAGER_PASS33
    struct CSoundEventManager* EventManager;
#else
    CGridListener* Listener;
#endif
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
    unsigned char Unrecovered3C[0x34];
    float UpdateRate;                      // +70, 00C36442 divides 1000 by this rate
#endif
};
struct CGridListenerLink {
    unsigned char Unrecovered00[4];
    CGridListenerHolder* Holder;
};
#ifdef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
#include "libpk/CResourceLists.h"          // opt-in (row 0x00C2A340): CResourceKeyIndex, the map at +68
#endif
struct CGridCursorWorld {
    CGridListenerLink* Link;
#ifdef FABLE_RETAIL_AMBIENT_EVENT_PASS32
#ifdef FABLE_RETAIL_AMBIENT_ZONE_PASS32
    unsigned char Unrecovered04[0xc4];
    float InterpolationTime;               // +C8, passed to the zone cube at 00C36466
#else
#ifdef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
    unsigned char Unrecovered04[0x64];
    CResourceKeyIndex ByHandle;             // +68, as CResourceRegistry has it: searched with the handle that the provider gives
    unsigned char Unrecovered98[0x34];
#endif
#ifndef FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
    unsigned char Unrecovered04[0xc8];
#endif
#endif
    bool ProviderDisabled;                 // +CC, checked by both provider queries
    bool Disabled;                         // +CD, suppresses grid updates and due events
    bool UseDistanceRange;                 // +CE, enables the zone min/max override
    unsigned char UnrecoveredCF;
    struct CGridHeightProvider* Provider;   // +D0
#else
    unsigned char Unrecovered04[0xc9];
    bool Disabled;
#endif
    CSequenceTrack* FindTrack(const CGridCellKey& key);
    float GetTrackHeight(const CGridCellKey& key);
};
#endif
