// CNavigatorManager::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CNavigatorManager inlined (destroying QueueManager, QuadTrees, then ~CClassFactory), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCNavigatorManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A175A0, 48 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity: CNavigatorManager -- proven; evidence: vtable 0x0129CA84 slot 0 (RTTI .?AVCNavigatorManager@@ : CClassFactory); the destroyed members are Ego_r.pdb QueueManager (CNavigatorQueueManager, +0x2C: its only member is the list<pair<long, const CNavigatorBase*> > Navigators, whose base destructor 0x00A16CB0 is called) and QuadTrees (list<CNavQuadTreeMap>, +0x24, its destructor 0x00A17570); 0x00A37360 stores the CClassFactory vtable 0x0129CF70 (PDB name set: the protected ??1CClassFactory@@MAE@XZ).
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies.
// Callees: ~_List_base<pair<long, const CNavigatorBase*> > 0x00A16CB0 (the implicit ~CNavigatorQueueManager), ~list<CNavQuadTreeMap> 0x00A17570 (the higher one of the pair 0x00A17510 / 0x00A17570), CClassFactory::~CClassFactory 0x00A37360, operator delete 0x00BFE9BC.
// Shape: no vtable store -- VC7.1 resets the vptr only in user-written destructors, and every destructor between this class
//   and CClassFactory is implicit (CClassFactory's own one stores its vtable); member destructors run in reverse declaration order.
//   The deleting destructor is emitted with the vtable, i.e. in a TU that constructs the class: the constructor
//   0x00A15670 is that TU.
// Classes: engine/CNavigatorManager.h over engine/CClassFactory.h (account C, 2026-12-27; before, a local model).
// Before (LF5_MAKEONE_1) a file-local helper MakeOne of this row constructed the class; it is gone, the row has no code
//   of its own.
// Thin row: the function stands in the unit of 0x00A15670, which writes the class table; no code of its own here.
#include "../src/compiled/00/a1/CNavigatorManager_CNavigatorManager_00a15670.cpp"
