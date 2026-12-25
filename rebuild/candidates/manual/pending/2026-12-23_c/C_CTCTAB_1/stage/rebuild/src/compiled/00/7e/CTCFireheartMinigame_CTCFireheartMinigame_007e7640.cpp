// CTCFireheartMinigame::CTCFireheartMinigame(CThing&) -- CTCBase(thing), no session / forced quit / initialisation / move, an empty scripted-thing handle and primitive-handle vector, then the minigame def taken from the parent's definition
// Leaf: ??0CTCFireheartMinigame@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCFireheartMinigame@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//
// Retail 0x007E7640, 109 bytes (`ret 4`). Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, the
// CBaseObject root ctor @ 0x0099A380 (vtable 0x0129A7D8, +4 nulled; manifest
// "CBaseIntelligentPointer"), CDefClassBase::GetSubDef<CFireheartMinigameDef> @ 0x007E7D80 (manifest
// template name is a byte twin). Vtables 0x012709CC = CTCFireheartMinigame, 0x0127094C =
// CScriptGameResourceObjectScriptedThingBase.
// Layout = Ego_r.pdb CTCFireheartMinigame (no shift before the vector): InSession +0x4c, ForceQuit
// +0x4d, Initialised +0x54, Moving +0x70, ScriptData +0x78 (0x10: CBaseObject + PImp {Data, Info}),
// QuitWithDelay +0x88, Handles +0x8c (12-byte retail vector), PDef +0x98; retail CThing def pointer
// object +0x70.
// Shape: plain initialisers with one zero register (ebx); ScriptData addressed once in edi (root ctor,
// vtable store, the PImp words from an embedded zeroing member, the landed 0x00D80C30 model); the body
// passes the PDef address formed for its zero store.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CThing;
class CFireheartMinigameDef;

template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
    T* operator->() const { return Object; }
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x007E7D80 ??$GetSubDef@VCFireheartMinigameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCFireheartMinigameDef@@@@@Z (was ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@$$CBVCFireheartMinigameDef@@@@@Z)
class CDefClassBase { public:
    template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const;   // 0x007E7D80
};

class CThing { public:
    unsigned char              _pad00[0x70];
    CDefPointer<CDefClassBase> PDef;                        // +0x70
};

#include "engine/CCountedPointer.h"
void operator delete(void* p);                         // 0x00BFE9BC (MSVCR71)
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

template <class T> struct SRetailAllocProxy {
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {                   // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};
class CEnginePrimitiveHandle;

class CTCFireheartMinigame : public CTCBase {   // vtable 0x012709CC
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCFireheartMinigame();   // 0x007E7ED0, called by the deleting destructor 0x007E7EB0
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
public:
    CThing*  Markers[4][4];                                 // +0x0c
    bool     InSession;                                     // +0x4c
    bool     ForceQuit;                                     // +0x4d
    CThing*  CurrentMarker;                                 // +0x50
    bool     Initialised;                                   // +0x54
    bool     BlocksActive[4][4];                            // +0x55
    long     XPos;                                          // +0x68
    long     YPos;                                          // +0x6c
    bool     Moving;                                        // +0x70
    CTCBase* PTCOldPhysics;                                 // +0x74
    CScriptGameResourceObjectScriptedThingBase ScriptData;  // +0x78
    bool     QuitWithDelay;                                 // +0x88
    CRetailVector<CEnginePrimitiveHandle> Handles;          // +0x8c
    CDefPointer<const CFireheartMinigameDef> PDef;          // +0x98
    CTCFireheartMinigame(CThing& thing);
};

CTCFireheartMinigame::CTCFireheartMinigame(CThing& thing)
    : CTCBase(thing)
    , InSession(false)
    , ForceQuit(false)
    , Initialised(false)
    , Moving(false)
    , ScriptData()
    , QuitWithDelay(false)
    , Handles()
    , PDef()
{
    ParentThing->PDef->GetSubDef(&PDef);
}