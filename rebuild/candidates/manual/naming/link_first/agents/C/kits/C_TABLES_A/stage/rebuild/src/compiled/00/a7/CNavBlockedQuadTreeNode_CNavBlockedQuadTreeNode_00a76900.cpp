// CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(const CNavBlockedQuadTreeNode& other) -- copy a blocked leaf: the other node's position, level and layer, flagged blocked
// Leaf: ??0CNavBlockedQuadTreeNode@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76900, 74 bytes, `ret 4`. Name: Ego_r.pdb ??0CNavBlockedQuadTreeNode@@QAE@ABV0@@Z
//   (the copy constructor: CBaseClassNonCopyable has no copy constructor, so it is user-written through the
//   CANavQuadTreeNode(position, level, layer) constructor); the catalog label agrees. Vtables 0x0129CBBC CANavQuadTreeNode,
//   0x0129DD3C CNavBlockedQuadTreeNode (rtti-vtables.tsv). Callee: CBaseClassNonCopyable() 0x0099A2F0.
// Layout: Ego_r.pdb CANavQuadTreeNode {vptr, Position +4, QuadTreeLevel +0xC, NavLayer +0xD, LeafNode +0xE, Blocked +0xF};
//   CNavBlockedQuadTreeNode adds nothing (0x10 bytes).
// Shape: the by-value level and layer are read before the inline base constructor runs (the level parked in the dead
//   argument slot, the layer in ebx); Blocked = true in the body merges with the base's Blocked = false.
// Types that the virtual functions below name (declarations only)
class CAFile;
class CANavQuadTreeNode;
class CNavRegion;
enum ENavQuadTreeNeighbours;
enum ENavQuadTreeNodeType;
template<class, int> class CSmallVector;
namespace std { template<class, class, class, class> class map; template<class, class> class list; template<class, class> struct pair; template<class> class allocator; template<class> struct less; }
class C2DVector {
public:
    float X;                                            // +0x00
    float Y;                                            // +0x04
    C2DVector(const C2DVector& other) : X(other.X), Y(other.Y) { }
};
class CBaseClassNonCopyable {                           // Ego_r.pdb: protected constructor, protected virtual destructor
protected:
    CBaseClassNonCopyable();                            // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();
};
class CANavQuadTreeNode;
class CNavRegion;
template <class T, int N> class CSmallVector {          // Ego_r.pdb CSmallVector<const CANavQuadTreeNode*, 8>, 8 bytes
public:
    T*          Start;                                  // +0x00
    signed char Size;                                   // +0x04
    CSmallVector() : Start(0), Size(0) { }
};
class CANavQuadTreeNode : public CBaseClassNonCopyable {   // vtable 0x0129CBBC, 0x10 bytes
public:
    C2DVector     Position;                             // +0x04
    unsigned char QuadTreeLevel;                        // +0x0C
    unsigned char NavLayer;                             // +0x0D
    bool          LeafNode;                             // +0x0E
    bool          Blocked;                              // +0x0F
    CANavQuadTreeNode(const C2DVector& position, unsigned char level, unsigned char layer)
        : Position(position), QuadTreeLevel(level), NavLayer(layer)
    {
        LeafNode = true;
        Blocked = false;
    }
    virtual ~CANavQuadTreeNode() { }
    virtual const CSmallVector<CANavQuadTreeNode const *,8>* GetNeighbours() const;
    virtual CSmallVector<CANavQuadTreeNode const *,8>* GetNeighbours();
    virtual bool HasNeighbours() const = 0;
    virtual bool IsNeighbourOf(const CANavQuadTreeNode*) const;
    virtual long GetRegionID() const = 0;
    virtual ENavQuadTreeNodeType GetNodeType() const = 0;
    virtual const CNavRegion* GetRegion() const;
    virtual unsigned char GetPreferabilityCost() const;
    virtual bool IsSwitchable() const;
    virtual bool IsSwitchableOn(unsigned __int64) const;
protected:
    virtual const CANavQuadTreeNode* GetLeafNodeAt(const C2DVector&) const = 0;
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode *,std::allocator<CANavQuadTreeNode *> >&) = 0;
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode *,std::allocator<CANavQuadTreeNode *> >&) = 0;
    virtual bool RemoveRegionZero() = 0;
    virtual unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const = 0;
    virtual void SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode*);
    virtual void SetUpNeighbours(ENavQuadTreeNeighbours, CANavQuadTreeNode*);
    virtual void CalculateChildrenNeighbours();
    virtual void RemoveNeighbours();
    virtual void AddToIndexTable(long&, std::map<CANavQuadTreeNode const *,long,std::less<CANavQuadTreeNode const *>,std::allocator<std::pair<CANavQuadTreeNode const * const,long> > >&) const = 0;
    virtual void SaveToFile(CAFile&, const std::map<CANavQuadTreeNode const *,long,std::less<CANavQuadTreeNode const *>,std::allocator<std::pair<CANavQuadTreeNode const * const,long> > >&, bool, const C2DVector&) const = 0;
    virtual void ConvertIndexesToPointers(const std::map<long,CANavQuadTreeNode *,std::less<long>,std::allocator<std::pair<long const ,CANavQuadTreeNode *> > >&) = 0;
public:

};

class CNavBlockedQuadTreeNode : public CANavQuadTreeNode {
public:
    virtual bool HasNeighbours() const;
    virtual long GetRegionID() const;
    virtual ENavQuadTreeNodeType GetNodeType() const;
protected:
    virtual const CANavQuadTreeNode* GetLeafNodeAt(const C2DVector&) const;
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode *,std::allocator<CANavQuadTreeNode *> >&);
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode *,std::allocator<CANavQuadTreeNode *> >&);
    virtual bool RemoveRegionZero();
    virtual unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const;
    virtual void AddToIndexTable(long&, std::map<CANavQuadTreeNode const *,long,std::less<CANavQuadTreeNode const *>,std::allocator<std::pair<CANavQuadTreeNode const * const,long> > >&) const;
    virtual void SaveToFile(CAFile&, const std::map<CANavQuadTreeNode const *,long,std::less<CANavQuadTreeNode const *>,std::allocator<std::pair<CANavQuadTreeNode const * const,long> > >&, bool, const C2DVector&) const;
    virtual void ConvertIndexesToPointers(const std::map<long,CANavQuadTreeNode *,std::less<long>,std::allocator<std::pair<long const ,CANavQuadTreeNode *> > >&);
private:
   // vtable 0x0129DD3C, 0x10 bytes
public:
    CNavBlockedQuadTreeNode(const CNavBlockedQuadTreeNode& other);
    virtual ~CNavBlockedQuadTreeNode() { }
};

CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(const CNavBlockedQuadTreeNode& other)
    : CANavQuadTreeNode(other.Position, other.QuadTreeLevel, other.NavLayer)
{
    Blocked = true;
}