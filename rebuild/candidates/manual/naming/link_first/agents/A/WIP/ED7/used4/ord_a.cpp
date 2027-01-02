void __cdecl operator delete[](void*);
void* __cdecl operator new(unsigned int); void __cdecl operator delete(void*);
template <class T, long N> class CSmallVector { protected: T* Start; signed char Size;
public: CSmallVector() : Start(0), Size(0) {} ~CSmallVector() { Clear(); } void clear() { Clear(); } long size() const { return Size; }
protected: void Clear() { delete[] Start; Start = 0; Size = 0; } };
class CEntry { public: int a; };
class CThingComponentSet { public: CSmallVector<CEntry,8> Entries; };
class CBase { public: CBase() {} virtual ~CBase() {} virtual long GetSize() { return 4; } };
class CMulti : public CBase { public: CThingComponentSet Components; virtual long GetSize() { return sizeof(CMulti); } };
class CPhysics : public CBase { public: float f; virtual long GetSize() { return sizeof(CPhysics); } };
CBase* Alloc1() { return new CMulti; }
CBase* Alloc2() { return new CPhysics; }
