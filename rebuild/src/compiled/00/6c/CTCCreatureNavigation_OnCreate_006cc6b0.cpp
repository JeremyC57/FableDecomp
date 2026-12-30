// CTCCreatureNavigation::OnCreate() -- build the creature's possible navigators from its def's navigator type list (A* or flyer, each created by the world's navigator manager over a ground-navigator view of the creature) and start with the first one
// Leaf: ?OnCreate@CTCCreatureNavigation@@UAEXXZ
//
// Retail 0x006CC6B0, 321 bytes (plain `ret`).
// Callees: CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<CThingCreatureDef>(long, CDefPointer<const ..>*) const @
// 0x00513160, CTCBase::GetThingManager() @ 0x00686AE0, CGroundNavigatorExternalInterface ctor @ 0x006CD890 / dtor @ 0x006CDD50,
// CNavigatorAStar::Create @ 0x00A1CBF0 and CNavigatorFlyer::Create @ 0x00A18F70 (both `__fastcall`), the inlined push_back's
// growth path `_M_insert_overflow` @ 0x006CD5A0, the def's virtual slot 1 on release.
// Layout: Ego_r.pdb CTCCreatureNavigation PNavigator +0x0c, PossibleNavigators +0x10 (12-byte STLport vector in retail);
// Shape: each case loads the creature and the navigator manager into locals before building the temporary ground-navigator
// interface (the call's right-to-left order would build the interface first); push_back takes its value by value (one shared
// slot for both cases) and its growth path has a same-TU auto_inline(off) stand-in (one tag slot); the type list is bound once
// as `const vector& types = def->NavigatorTypes` -- spelled `def->` in the loop, VC7.1 proves the def non-null and drops the
// release's null test.
// CThingCreatureDef NavigatorTypes at retail +0xc8 (PDB +0xcc: an earlier 16-byte PDB vector is 12 bytes in retail);
// the thing manager's navigator manager +0x34; CThing's definition index is the word at +0x8c.
// B_GETDEF_1 (2026-12-22): the row-local manager, def pointer and stand-in body of GetDef<CThingCreatureDef>(long) (0x00513160) are gone; the shared headers give the same copy as the home. The navigator constructor 0x006CD890 takes a reference, as in both PDBs. Leaf unchanged.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include <new>
#include "stlport/fable_containers.h"

#include "fable_string.h"
class CThing;
class CTCBase;
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
enum ENavigatorType { NAVIGATOR_TYPE_NONE = 0, NAVIGATOR_TYPE_ASTAR = 1, NAVIGATOR_TYPE_FLYER = 2 };
struct CNavigatorTypeVector {                           // STLport vector<ENavigatorType>
    ENavigatorType* _M_start;
    ENavigatorType* _M_finish;
    ENavigatorType* _M_end_of_storage;
    const ENavigatorType* begin() const { return _M_start; }
    const ENavigatorType* end() const { return _M_finish; }
};
class CThingCreatureDef : public CDefClassBase { public:
    unsigned char        _pad08[0xc8 - sizeof(CDefClassBase)];
    CNavigatorTypeVector NavigatorTypes;                // +0xc8
};
class CThing { public:
    unsigned char  _pad00[0x8c];
    unsigned short DefIndex;                            // +0x8c
};
class CThingCreatureBase;
class CNavigatorManager;
class CThingManager { public:
    unsigned char      _pad00[0x34];
    CNavigatorManager* NavigatorManager;                // +0x34
};
class CNavigatorExternalInterface { public:
    virtual void v00();
    virtual ~CNavigatorExternalInterface();
};
class CGroundNavigatorExternalInterface : public CNavigatorExternalInterface { public:
    CThingCreatureBase* Creature;                       // +0x04
    float               Radius;                         // +0x08
    CGroundNavigatorExternalInterface(CThingCreatureBase& creature);   // 0x006CD890
    ~CGroundNavigatorExternalInterface();               // 0x006CDD50
};
class CNavigatorBase;
class CNavigatorAStar { public:
    static CNavigatorAStar* __fastcall Create(CNavigatorManager& manager, const CNavigatorExternalInterface& external);   // 0x00A1CBF0
};
class CNavigatorFlyer { public:
    static CNavigatorFlyer* __fastcall Create(CNavigatorManager& manager, const CNavigatorExternalInterface& external);   // 0x00A18F70, Ego_r.pdb and FableWin.pdb
};
class CTCBase {
public:
    virtual ~CTCBase();
    CThing* ParentThing;                                // +0x04
    bool    ToBeRemoved;                                // +0x08
    bool    IsInGlobalUpdateTCs;                        // +0x09
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
    CThingManager& GetThingManager();                   // 0x00686AE0 (Ego_r.pdb IAE)
};
class CTCCreatureNavigation : public CTCBase {
public:
    CNavigatorBase*  PNavigator;                        // +0x0c
    std::vector<CNavigatorBase*> PossibleNavigators;                // +0x10
    virtual void OnCreate();                            // Ego_r.pdb ?OnCreate@CTCCreatureNavigation@@UAEXXZ
};

void CTCCreatureNavigation::OnCreate()
{
    CDefPointer<const CThingCreatureDef> def;
    GetDefinitionManager().GetDef(ParentThing->DefIndex, &def);
    const CNavigatorTypeVector& types = def->NavigatorTypes;
    for (const ENavigatorType* it = types.begin(); it != types.end(); ++it) {
        switch (*it) {
        case NAVIGATOR_TYPE_ASTAR: {
            CThingCreatureBase* creature = (CThingCreatureBase*)ParentThing;
            CNavigatorManager* manager = GetThingManager().NavigatorManager;
            PossibleNavigators.push_back((CNavigatorBase*)CNavigatorAStar::Create(*manager, CGroundNavigatorExternalInterface(*creature)));
            break;
        }
        case NAVIGATOR_TYPE_FLYER: {
            CThingCreatureBase* creature = (CThingCreatureBase*)ParentThing;
            CNavigatorManager* manager = GetThingManager().NavigatorManager;
            PossibleNavigators.push_back((CNavigatorBase*)CNavigatorFlyer::Create(*manager, CGroundNavigatorExternalInterface(*creature)));
            break;
        }
        }
    }
    if (!PossibleNavigators.empty())
        PNavigator = PossibleNavigators.front();
}
