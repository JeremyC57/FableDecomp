// CTCSwitchableNavigation::WouldBlockPos(const C3DVector& pos) -- find the navigation node under the position on its navigation layer and ask it whether this owner's thing blocks it
// Retry 10b (accessor sweep, FIXES B-4/B-5): the parent's UID is read through an inline accessor (`GetParentUID()`), which gives retail's 64-bit argument loads; the plain `ParentThing->GetUniqueID()` read gives the parked difference.
// Leaf: ?WouldBlockPos@CTCSwitchableNavigation@@QAE_NABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00787620, length 107 bytes (`ret 4`).
// Callees: CTCBase::GetWorld @ 0x00686A70 (navigator manager at CWorld+0x48), CTCBase::PeekWorldMap @ 0x00686D20,
// CWorldMap::GetNavigationLayerAt(const C3DVector&, CThing*) @ 0x0063E590 (null thing), CNavigatorManager::GetNodeAt(const C2DVector&,
// unsigned char layer) @ 0x00A14F70, the node's virtual slot 10 (+0x28) taking the owner's 64-bit UID (CThing+0x18/+0x1C).
// Layout: CTCSwitchableNavigation MapIndex +0x0C (Ego_r.pdb, unused here). CThing UID __int64 at +0x18.
// Shape: the 2D position is a named local built first (`C2DVector p(pos.X, pos.Y)`), the manager fetched before the layer call (kept in
// ebx); the node's answer is returned directly.
#include "engine/C3DVector.h"
class C2DVector { public:
    float X, Y;
    C2DVector(float x, float y) : X(x), Y(y) { }
};
#include "engine/CThing.h"
class CANavQuadTreeNode { public:
    virtual void n00(); virtual void n01(); virtual void n02(); virtual void n03(); virtual void n04();
    virtual void n05(); virtual void n06(); virtual void n07(); virtual void n08(); virtual void n09();
    virtual bool WouldBeBlockedBy(__int64 thingUID);   // slot 10 (+0x28)
};
class CNavigatorManager { public:
    const CANavQuadTreeNode* GetNodeAt(const C2DVector& position, unsigned char layer) const;   // 0x00A14F70 (Ego_r.pdb, const)
};
class CWorld { public:
    unsigned char _pad00[0x48];
    CNavigatorManager* NavigatorManager;        // +0x48
};
class CWorldMap { public:
    long GetNavigationLayerAt(const C3DVector& pos, const CThing* thing) const;   // 0x0063E590 (N3 S1_SIG2: Ego_r + FableWin ...PBVCThing@@@Z)
};
class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04
    __int64 GetParentUID() const { return ParentThing->GetUniqueID(); }
    bool ToBeRemoved;                           // +0x08
    bool IsInGlobalUpdateTCs;                   // +0x09
protected:
    CWorld& GetWorld() const;   // 0x00686A70 (Ego_r.pdb CTCBase, protected)
    const CWorldMap& PeekWorldMap() const;   // 0x00686D20 (Ego_r.pdb CTCBase, protected)
};
class CTCSwitchableNavigation : public CTCBase { public:
    long MapIndex;                              // +0x0c
    bool WouldBlockPos(const C3DVector& pos);
};

bool CTCSwitchableNavigation::WouldBlockPos(const C3DVector& pos)
{
    C2DVector p(pos.X, pos.Y);
    CNavigatorManager* navigator = GetWorld().NavigatorManager;
    CANavQuadTreeNode* node = (CANavQuadTreeNode*)navigator->GetNodeAt(p, (unsigned char)PeekWorldMap().GetNavigationLayerAt(pos, 0));
    if (node)
        return node->WouldBeBlockedBy(GetParentUID());
    return false;
}