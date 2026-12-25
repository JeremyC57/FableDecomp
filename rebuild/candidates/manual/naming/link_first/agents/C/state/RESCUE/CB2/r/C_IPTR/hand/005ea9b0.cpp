// CTCTavernGame::CreateGamePiece(long defIndex) -- create a game-piece object at the owner's position, give it the owned-entity TCs pointing back at the owner
// Leaf: ?CreateGamePiece@CTCTavernGame@@QAEPAVCThingObject@@J@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EA9B0, length 520 bytes, `ret 4`; called by the landed
// CTCTavernGameCoinBase::AddNewCoin (0x008EFA00).
// Callees: CTCBase::PeekPlayerManager @ 0x00686D50, CPlayerManager::GetMainPlayerNumber @ 0x00449700 (Ego_r.pdb; catalog "DrawGetEnvironment"),
// CThing::GetPos @ 0x004C73D0, CThingObject::Create (static __fastcall, Ego_r.pdb) @ 0x00703210, CCharString(const char*, long)
// @ 0x0099EBF0 / ~ 0x0099EAE0, CThing::AddTC(const CCharString&, bool, const CTCParamsBase*) @ 0x004C9D60,
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem
// 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10, CTCOwnedEntity::SetPOwner @ 0x007E8590.
// Layout: retail CThing interface bitset +0x20 / map +0x44, the bitfield byte +0x91 and graphic +0x60; the
// interface-0x32 component keeps its owner CIntelligentPointer<const CThing> at +0x0c; the interface-0x5b component its flag
// byte at +0x59.
// Shape: each lookup is the `T* p; GetInterface(type, &p);` out-parameter form whose miss path reads the never-written
// local (it shares the dead defIndex argument slot with the key and the string temporaries).
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CCHARSTRING

#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Forward, Up;
    CRightHandedSet(float fx, float fy, float fz, float ux, float uy, float uz)
    {
        Forward.X = fx; Forward.Y = fy; Forward.Z = fz;
        Up.X = ux; Up.Y = uy; Up.Z = uz;
    }
};

class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CBaseObject* PData;                                 // +0x04
    CBaseIntelligentPointer();                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                         // 0x00A01C10
    void SetPItem(CBaseObject* item);                   // 0x00A01B90
    CBaseObject* GetPItem() const;                      // 0x00A01B50
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();                                 // vtable 0x01237F1C
    CIntelligentPointer(T* item) { SetPItem((CBaseObject*)item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        SetPItem(other.GetPItem());
        return *this;
    }
};

class CTCParamsBase;
class CThing;
struct CGraphic {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void SetVisible(bool visible);              // +0x90
};

struct CTCOwnedEntityA {                                // interface 0x32
    unsigned char _pad00[0x0c];
    CIntelligentPointer<const CThing> POwner;                 // +0x0c
};
class CTCOwnedEntity { public:                                 // interface 0x33
    void SetPOwner(CThing* owner);                      // 0x007E8590
};
struct CTCInterface5B {                                 // interface 0x5b
    unsigned char _pad00[0x59];
    unsigned char Flags;                                // +0x59
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
   // 0x00449700 (Ego_r.pdb)
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"

class CTCTavernGame : public CTCBase { public:
    void*   __vftable;                                  // +0x00
    CThing* ParentThing;                                // +0x04
    CThingObject* CreateGamePiece(long defIndex);
};

CThingObject* CTCTavernGame::CreateGamePiece(long defIndex)
{
    long player = PeekPlayerManager().GetMainPlayerNumber();
    C3DVector pos = ParentThing->GetPos();
    CRightHandedSet rh(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    CThingObject* piece = CThingObject::Create(defIndex, pos, player, &rh, 0, "");
    piece->Graphic->SetVisible(false);
    piece->_flags91 |= 2;
    piece->AddTC("CTCCreatedEntity", false, 0);
    CTCOwnedEntityA* owned;
    piece->GetInterface(TCI_CREATED_ENTITY, &owned);
    owned->POwner = CIntelligentPointer<const CThing>(ParentThing);
    piece->AddTC("CTCOwnedEntity", false, 0);
    CTCOwnedEntity* entity;
    piece->GetInterface(TCI_OWNED_ENTITY, &entity);
    entity->SetPOwner(ParentThing);
    CTCInterface5B* tc5b;
    piece->GetInterface(TCI_GRAPHIC_APPEARANCE_NEW, &tc5b);
    tc5b->Flags |= 2;
    piece->SetActive(false);
    return piece;
}