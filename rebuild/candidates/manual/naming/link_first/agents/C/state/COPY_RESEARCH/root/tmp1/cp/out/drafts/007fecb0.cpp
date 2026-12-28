// CTCUserActionPointBase::UpdateBlockedActionPoints() -- at most every 10 frames, re-tests every blocked action point: those still blocked (for a live owner) stay blocked, the rest go back to the free list
// Leaf: ?UpdateBlockedActionPoints@CTCUserActionPointBase@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 27 (family acc, DECISIONS_W26 D5): UpdateBlockedActionPoints is protected in both PDBs (IAE). Was public (QAE).
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::_M_insert_overflow(..., const __true_type&, unsigned long, bool).
//   The same-TU operator= body (0x00454886) is the vector's ??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z (was ??4CLongVector@@).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FECB0, 291 bytes (plain `ret`; Ego_r.pdb
// `?UpdateBlockedActionPoints@CTCUserActionPointBase@@IAEXXZ`).
// Callees: GFGetCurrentFrame() 0x0049D870 (x2, `__fastcall` with no arguments); CBaseIntelligentPointer::GetPItem()
//          0x00A01B50 (x3); IsActionPointIndexBlocked(CThing&, C3DVector&, CRightHandedSet&, long) const (virtual slot 28,
//          `call [edx+70h]`); vector<long>::_M_insert_overflow 0x00440990 (both push_backs); vector<long>::operator=
//          0x00454886; free 0x00BFEA14 (the local vector's storage).
// Layout (retail, 12-byte vectors): FreeActionPointIndexes +0x0c, BlockedActionPointIndexes +0x18, NumberOfActionPoints
//          +0x24, FrameOfNextCheck +0x28, PThing +0x2c (PDB +0x34).
// Shape: the still-blocked list is a local vector whose finish pointer stays in ebp (reloaded after an overflow insert);
//        the index is copied into a named local (the push_back reference); the live owner is fetched into a named
//        CThing* before the virtual test (GetPItem runs ahead of the argument pushes) and the blocked arm `continue`s; the position and frame out-locals are
//        uninitialised function-scope locals; the two out-of-line vector<long> members are this TU's view of retail's
//        link-time knowledge, so they are defined above as stand-ins under auto_inline(off): the overflow insert as the
//        landed STLport body (CWorldMap::LoadTopologyFromFile 0x004FF080), operator= as the STLport assignment (it only
//        reads its argument, so the local's start pointer survives the call in edi).
class CThing;
class CBaseObject;
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Forward; C3DVector Up; };

#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30   // the grow function visible and called (0x00440990)
#include "stlport/fable_vector_long_assign_size.h"   // brings stlport/fable_containers.h; vector<long>::operator= as Fable.exe holds it (0x00454886)
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};            // 0x0049D870


class CThing {
public:
    unsigned char _pad[0x91];
    unsigned char m_flags;                      // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags & 1) != 0; }
};
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p.GetPItem()->IsDead())
            return true;
    }
    return false;
}

struct CTCUserActionPointBase {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual bool IsActionPointIndexBlocked(CThing& thing, C3DVector& position, CRightHandedSet& rh, long index) const;   // slot 28 (+0x70)
    CThing*       ParentThing;                  // +0x04 (CTCBase)
    unsigned char _pad_0x08[4];
    std::vector<long>   FreeActionPointIndexes;       // +0x0c
    std::vector<long>   BlockedActionPointIndexes;    // +0x18
    long          NumberOfActionPoints;         // +0x24
    long          FrameOfNextCheck;             // +0x28
    CIntelligentPointer<CThing> PThing;             // +0x2c
protected:
    void UpdateBlockedActionPoints();               // protected (Ego_r.pdb / FableWin.pdb IAE)
};

void CTCUserActionPointBase::UpdateBlockedActionPoints()
{
    if (BlockedActionPointIndexes.empty())
        return;
    if (CWorld::GetFrame() <= FrameOfNextCheck)
        return;
    std::vector<long> stillBlocked;
    C3DVector position;
    CRightHandedSet rh;
    for (long* it = BlockedActionPointIndexes.begin(); it != BlockedActionPointIndexes.end(); ++it) {
        long index = *it;
        if (IS_THING_ALIVE(PThing)) {
            CThing* thing = PThing.GetPItem();
            if (IsActionPointIndexBlocked(*thing, position, rh, index)) {
                stillBlocked.push_back(index);
                continue;
            }
        }
        FreeActionPointIndexes.push_back(index);
    }
    BlockedActionPointIndexes = stillBlocked;
    FrameOfNextCheck = CWorld::GetFrame() + 10;
}