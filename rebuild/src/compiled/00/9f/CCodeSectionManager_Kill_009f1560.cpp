// CCodeSectionManager::~CCodeSectionManager() -- destroy the section and name maps, then the singleton base.
// Retail 009F1560,185 bytes; called by deleting destructor009F1540 (RTTI0129C764 CCodeSectionManager).
// The compiler's own destructor (COMPGEN in the type records of Ego_r.pdb and FableWin.pdb): it stores no table of its own class, only
// 0x0129C75C, the table of CTBaseSingleton<CCodeSectionManager>. The maps stand at +0x04, +0x10 and +0x1C (engine/CCodeSectionManager.h).
// Leaf: ??1CCodeSectionManager@@UAE@XZ
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CCHARSTRING_ULONG_CLEAR_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_CCODESECTIONMANAGER_IMPLICIT_DTOR
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include "engine/CCodeSectionManager.h"
// STLport's body, given here because the tree's clear() 0x005795C3, which it holds expanded, is size code in Fable.exe and this file's options are for speed
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <> inline std::_Rb_tree<CCharString, std::pair<const CCharString, unsigned long>, std::_Select1st<std::pair<const CCharString, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long> > >::~_Rb_tree() { clear(); }   // 0x0057988C
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
// Fidelity: scaffolding, not retail: makes the compiler write its own destructor of the class; internal to this TU, never called.
namespace { void EmitCCodeSectionManagerDestructor(CCodeSectionManager* p) { p->CCodeSectionManager::~CCodeSectionManager(); } }
