// Leaf: ?FindQuestsForActiveRegion@CTCInventoryMap@@AAEXXZ
// CTCInventoryMap::FindQuestsForActiveRegion() -- rebuilds ActiveRegionQuestPositions: the marker position of every active quest that contains the active region (zero markers skipped)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// S1_QM2 (PLAN4 agent B): the local CActiveQuest record nests in the local CQuestManager model, so the out-of-line ContainsRegion call binds the
//   PDB spelling ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z (Ego_r.pdb + FableWin.pdb; the self of 0x004AFD80) instead of
//   ?ContainsRegion@CActiveQuest@@QBE_NABVCRegion@@@Z. A move in place of the models the row already carries; the full header port waits on
//   the vector<C2DCoordI> STLport instance (0x00618550, three spellings) and stays a T3 port line.
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FD0F0, length 224 bytes (+ int3 padding); speed TU (no frame pointer).
// Callees: CTCBase::PeekWorld() const @ 0x00686A80 (manifest "CViewBase::GetDisplayEngine" is propagated), CWorld virtual slot 13 (+0x34,
// PeekWorldMap), CWorldMap::GetRegion(long) @ 0x004FC180 (CRegion&), CQuestManager::CActiveQuest::ContainsRegion(const CRegion&) const
// @ 0x004AFD80 (manifest "CHitParameters::IsDivineWrathStrike" is propagated), vector<C2DCoordI>::_M_insert_overflow(pos, x, __false_type,
// n, bool) @ 0x00618550 (manifest "CVector_InsertRange"); the active-quest list is CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass(0x013B89FC)->ActiveQuests (+0x38).
// Layout: retail ActiveRegionQuestPositions +0x1DC (12-byte vector of 8-byte C2DCoordI; PDB +0x224), ActiveRegionIndex +0x238; CQuestManager::
// ActiveQuests at +0x38 (4-byte STLport list of CCountedPointer<CActiveQuest> nodes, the quest pointer at node +8); CActiveQuest::
// MarkerPosition +0x1C (PDB +0x20).
// Shape: the active-quest list is held by reference (ebp = its address; end() re-reads the sentinel each pass) and the loop node is
// declared before the quest pointer so that node takes edi and quest ebx; the marker is a reference (its Y is read through the lea'd pointer); the inline STLport clear() is erase(begin, end): the copy loop over (finish - end)/8 = 0 elements survives and the finish store
// follows; the region reference is a frame local re-read for every ContainsRegion push; the inline push_back is the landed
// PushBackConstant form (placement copy when there is room, else _M_insert_overflow with the empty tag homed in the frame byte).
#include <new>
struct __false_type { __false_type() { } };
class C2DCoordI { public:
    long X;
    long Y;
};
struct CCoordVector {                              // std::vector<C2DCoordI> (12 bytes)
    C2DCoordI* _M_start;
    C2DCoordI* _M_finish;
    C2DCoordI* _M_end_of_storage;
    C2DCoordI* begin() { return _M_start; }
    C2DCoordI* end() { return _M_finish; }
    static C2DCoordI* copy(C2DCoordI* first, C2DCoordI* last, C2DCoordI* result)
    {
        for (long n = last - first; n > 0; --n) {
            *result = *first;
            ++first;
            ++result;
        }
        return result;
    }
    C2DCoordI* erase(C2DCoordI* first, C2DCoordI* last)
    {
        C2DCoordI* i = copy(last, _M_finish, first);
        _M_finish = i;
        return first;
    }
    void clear() { erase(begin(), end()); }
    void _M_insert_overflow(C2DCoordI* position, const C2DCoordI& x, const __false_type& tag, unsigned long n, bool atEnd);   // 0x00618550
    void push_back(const C2DCoordI& x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) C2DCoordI(x);
            ++_M_finish;
        }
        else
            _M_insert_overflow(_M_finish, x, __false_type(), 1, true);
    }
};
class CRegion;
class CWorldMap { public:
public:
    const CRegion& GetRegion(long) const;   // 0x004FC180
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();              // slot 12
    virtual CWorldMap* PeekWorldMap() const;             // slot 13 (+0x34)
};
class CQuestManager { public:                     // (S1_QM2) the local model nests its active-quest record and list types, as the PDBs do
    struct CActiveQuest {                          // CQuestManager::CActiveQuest
        unsigned char _pad00[0x1c];
        C2DCoordI MarkerPosition;                  // +0x1c (PDB +0x20)
        bool ContainsRegion(const CRegion& region) const;    // 0x004AFD80 ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z
    };
    struct CActiveQuestNode {                      // STLport list<CCountedPointer<CActiveQuest>> node
        CActiveQuestNode* _M_next;
        CActiveQuestNode* _M_prev;
        CActiveQuest*     Data;                    // +0x08 CCountedPointer::Data
        void*             Info;
    };
    struct CActiveQuestList {                      // STLport list<CCountedPointer<CActiveQuest>> (4 bytes: the sentinel)
        CActiveQuestNode* _M_node;
        CActiveQuestNode* begin() const { return _M_node->_M_next; }
        CActiveQuestNode* end() const { return _M_node; }
    };
    unsigned char _pad00[0x38];
    CActiveQuestList ActiveQuests;                 // +0x38
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CTCBase
{
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};
namespace NInventory {
class CTCInventoryBase : public CTCBase
{
public:
};
}

class CTCInventoryMap : public NInventory::CTCInventoryBase { public:
    unsigned char _pad00[0x1dc];
    CCoordVector  ActiveRegionQuestPositions;      // +0x1dc
    unsigned char _pad1e8[0x238 - 0x1e8];
    long          ActiveRegionIndex;               // +0x238
    private:
    void FindQuestsForActiveRegion();
    public:
};
void CTCInventoryMap::FindQuestsForActiveRegion()
{
    ActiveRegionQuestPositions.clear();
    const CRegion& region = PeekWorld().PeekWorldMap()->GetRegion(ActiveRegionIndex);
    CQuestManager::CActiveQuestNode* node;
    CQuestManager::CActiveQuest* quest;
    const CQuestManager::CActiveQuestList& quests = CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().ActiveQuests;
    for (node = quests.begin(); node != quests.end(); node = node->_M_next) {
        quest = node->Data;
        if (quest->ContainsRegion(region)) {
            const C2DCoordI& marker = quest->MarkerPosition;
            if (marker.X != 0 || marker.Y != 0)
                ActiveRegionQuestPositions.push_back(marker);
        }
    }
}