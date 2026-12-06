// CAIStateGroup_GameMaster::GetSeat() -- collect the pub's live tavern tables, then try them in order: take the table, and if it gives a game-master seat claim its food as the tankard and register the creature with the table's coin-golf game
// Leaf: ?GetSeat@CAIStateGroup_GameMaster@@MAE_NXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?GetSeat@CAIStateGroup_GameMaster@@QAE_NXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128BFC4 slot 14 = 0x0094CB40.
//   The row now defines FABLE_RETAIL_CCHARSTRING then FABLE_RETAIL_CAISTATEGROUPBASE (+_MEMBERS) before the base header (polymorphic retail branch; the
//   default branch flattens the vptr into data); members keep their offsets. Protected virtual.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Grade: RELOCATION_MATCH (retry A 11b) -- the STLport list<CThing*> destructor (0x00792240) gets a same-TU auto_inline(off) body, so VC sees the local list's address never escapes and keeps its header node in esi for the whole function (this spilled to [esp+0x1c]); push_back links through STLport insert's n/prev locals; operator= reads the source item into a local before SetPItem
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094CB40, 800 bytes (aligned frame, no EH frame).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (list nodes), ~list 0x00792240, CBaseIntelligentPointer GetPItem 0x00A01B50 /
//   ctor 0x00A01B10 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (CIntelligentPointer<CThingObject> vtable 0x0125A858,
//   CIntelligentPointer<CThing> vtable 0x01238C6C), CVectorMap::LowerBound 0x0040F020 (inlined GetInterface 0x21, 0xB8,
//   0xCF), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCTavernTable::GetSeat 0x007B8840 /
//   GetTankard 0x007B8590, CTCTavernGameCoinGolf's game-master setter 0x0094D430. Literal "ACTION_POINT_GAME_MASTER" @ 0x0129319C.
// Layout: Ego_r.pdb CAIStateGroup_GoToPub base: PPub +0x14, PTable +0x24, PTankard +0x34, SeatIndex +0x3c, Pos +0x40, RHSet
//   +0x4c, ActionPointIndex +0x64; CThing interface bitset +0x20, map +0x44, Dead +0x91 bit 0; table list component
//   (interface 0x21) STLport list node at +0x0c.
#include "fable_compiler.h"
#include <stdlib.h>
#include <new>
#include "engine/CAIBrain.h"
#define FABLE_RETAIL_CCHARSTRING                 // (also below) before the base header, which includes fable_string.h
#define FABLE_RETAIL_CAISTATEGROUPBASE           // respell: the retail (polymorphic) branch, so the derived virtual adds no second vptr
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"
class CTCBase;
#include "engine/C3DVector.h"
class CRightHandedSet { public: float M[6]; };
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingObject : public CThing { public: };
class CThingAICreature : public CThing { public: };
class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CBaseObject*a0);                // 0x00A01B90
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v01();
    CIntelligentPointer(CThing* item) { SetPItem((CBaseObject*)item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    return ((CThing*)p.GetPItem()) != 0 && !((CThing*)p.GetPItem())->IsDead();
}
template <class T> struct CListNode {
    CListNode* _M_next;
    CListNode* _M_prev;
    T          _M_data;
};
template <class T> struct CStlList {               // STLport list<T> (node from malloc)
    CListNode<T>* _M_node;
    CStlList()
    {
        CListNode<T>* node = (CListNode<T>*)malloc(sizeof(CListNode<T>));
        node->_M_next = node;
        node->_M_prev = node;
        _M_node = node;
    }
    ~CStlList();                                   // 0x00792240 (body below)
    unsigned long size() const
    {
        unsigned long n = 0;
        for (CListNode<T>* p = _M_node->_M_next; p != _M_node; p = p->_M_next)
            ++n;
        return n;
    }
    T& front() { return _M_node->_M_next->_M_data; }
    void push_back(const T& x)
    {
        CListNode<T>* node = (CListNode<T>*)malloc(sizeof(CListNode<T>));
        new (&node->_M_data) T(x);
        CListNode<T>* n = _M_node;
        CListNode<T>* prev = n->_M_prev;
        node->_M_next = n;
        node->_M_prev = prev;
        prev->_M_next = node;
        n->_M_prev = node;
    }
    void pop_front()
    {
        CListNode<T>* node = _M_node->_M_next;
        CListNode<T>* next = node->_M_next;
        CListNode<T>* prev = node->_M_prev;
        prev->_M_next = next;
        next->_M_prev = prev;
        free(node);
    }
};
struct CPointerListNode {
    CPointerListNode* _M_next;
    CPointerListNode* _M_prev;
    CBaseIntelligentPointer _M_data;
};
struct CTCTableList {                           // interface 0x21
    unsigned char _pad00[0x0c];
    CPointerListNode* _M_node;                  // +0x0c STLport list
};
class CTCTavernTable { public:                         // interface 0xB8
    bool GetSeat(CThing& creature, C3DVector& pos, CRightHandedSet& set, long& actionPoint, long& seat,
                 const CCharString* actionPointName);   // 0x007B8840
    CThingObject* GetTankard(long seat);           // 0x007B8590
};
class CTCTavernGameCoinGolf { public:                  // interface 0xCF
};
struct CAIStateGroup_GoToPub : CAIStateGroupBase {
    CThingAICreature* GetCreature() const { return PBrain->Creature; }
    CBaseIntelligentPointer PPub;               // +0x14
    CBaseIntelligentPointer PBar;               // +0x1c
    CIntelligentPointer<CThingObject> PTable;   // +0x24
    CBaseIntelligentPointer PBarman;            // +0x2c
    CIntelligentPointer<CThing> PTankard;       // +0x34
    long SeatIndex;                             // +0x3c
    C3DVector Pos;                              // +0x40
    CRightHandedSet RHSet;                      // +0x4c
    long ActionPointIndex;                      // +0x64
};
struct CAIStateGroup_GameMaster : CAIStateGroup_GoToPub {
    protected: virtual bool GetSeat(); public:
};

// STLport list<CThing*>::~list() @ 0x00792240 (clear the nodes, free the header), compiled in this TU but kept
// out of line as in retail.
#pragma auto_inline(off)
template <> CStlList<CThing*>::~CStlList()
{
    CListNode<CThing*>* node = _M_node->_M_next;
    while (node != _M_node) {
        CListNode<CThing*>* next = node->_M_next;
        free(node);
        node = next;
    }
    free(_M_node);
}
#pragma auto_inline(on)

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0094D430 ?RegisterGameMaster@CTCTavernGame@@QAEXPAVCThingAICreature@@@Z (was ?SetGameMaster@CTCTavernGameCoinGolf@@QAEXPAVCThing@@@Z)
class CTCTavernGame { public: void RegisterGameMaster(CThingAICreature*); };
bool CAIStateGroup_GameMaster::GetSeat()
{
    CStlList<CThing*> tables;
    CTCTableList* tableList;
    if (!IS_THING_ALIVE(PPub) || !((CThing*)PPub.GetPItem())->GetTC(TCI_THING_OWNER, &tableList))
        return false;
    for (CPointerListNode* node = tableList->_M_node->_M_next; node != tableList->_M_node; node = node->_M_next) {
        if (IS_THING_ALIVE(node->_M_data) && ((CThing*)node->_M_data.GetPItem())->HasTC(TCI_TAVERN_TABLE))
            tables.push_back(((CThing*)node->_M_data.GetPItem()));
    }
    if (tables.size() == 0)
        return false;
    PTable = CIntelligentPointer<CThingObject>(0);
    while (tables.size() != 0) {
        PTable = CIntelligentPointer<CThingObject>(tables.front());
        tables.pop_front();
        CCharString name("ACTION_POINT_GAME_MASTER");
        CTCTavernTable* table;
        if (IS_THING_ALIVE(PTable) && ((CThing*)PTable.GetPItem())->GetTC(TCI_TAVERN_TABLE, &table)
            && table->GetSeat(*GetCreature(), Pos, RHSet, ActionPointIndex, SeatIndex, &name)) {
            PTankard = CIntelligentPointer<CThing>(table->GetTankard(SeatIndex));
            CTCTavernGameCoinGolf* golf;
            ((CThing*)PTable.GetPItem())->GetTC(TCI_TAVERN_GAME, &golf);
            reinterpret_cast<CTCTavernGame*>(golf)->RegisterGameMaster(GetCreature());
            return true;
        }
    }
    return false;
}