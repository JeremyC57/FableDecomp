void __cdecl operator delete[](void*);
void* __cdecl operator new(unsigned int); void __cdecl operator delete(void*);
template <class T, long N> class CSmallVector { protected: T* Start; signed char Size;
public: CSmallVector() : Start(0), Size(0) {} ~CSmallVector() { Clear(); } void clear() { Clear(); } long size() const { return Size; }
protected: void Clear() { delete[] Start; Start = 0; Size = 0; } };
class CNode { public: virtual bool HasNeighbours() const { return 0; } virtual long GetRegionID() const { return 0; } virtual ~CNode() {} };
class CLeaf : public CNode { public: CSmallVector<const CNode*,8> Neighbours; CLeaf(int); virtual bool HasNeighbours() const { return Neighbours.size() != 0; } void Reset(); virtual ~CLeaf(); };
CLeaf::CLeaf(int) {}
void CLeaf::Reset() { Neighbours.clear(); }
CLeaf::~CLeaf() {}
