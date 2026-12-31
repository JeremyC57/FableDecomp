import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
# 004ed2f1
new(S,'004ed2f1','''// std::__copy_backward_ptrs<CShopItemDef*, CShopItemDef*>(first, last, result, const __false_type&) -- STLport __copy_backward_ptrs over the 0x48-byte shop item defs, last to first (the SGI __copy_backward inlined)
// Leaf: ??$__copy_backward_ptrs@PAVCShopItemDef@@PAV1@@std@@YIPAVCShopItemDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ED2F1, length 98 bytes (size-optimised TU with frame pointers).
// Name: the STLport 4.6 form of this body on its real element type; the only caller is vector<CShopItemDef>::_M_fill_insert 0x004ED161 (no PDB name set lists the instance).
// Element: CShopItemDef, 0x48 bytes: the CDefClassBase part through its out-of-line operator= 0x00431F10, Type at +0x28, the 28-byte CShopItem at +0x2C.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPITEMDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CShopItemDef.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
template CShopItemDef* __fastcall std::__copy_backward_ptrs<CShopItemDef*, CShopItemDef*>(CShopItemDef*, CShopItemDef*, CShopItemDef*, const std::__false_type&);
''')
ed(S,'005079c0',('void TransferBinaryIn(CMemoryDataInputStream* stream, T* value);','void TransferBinaryIn(CMemoryDataInputStream& stream, T& value);'),
('TransferBinaryIn(CMemoryDataInputStream* stream, unsigned long* value)\n{\n    *value = (unsigned long)StandInSink((int)stream, (int)DefaultVal);','TransferBinaryIn(CMemoryDataInputStream& stream, unsigned long& value)\n{\n    value = (unsigned long)StandInSink((int)&stream, (int)DefaultVal);'),
('traits.TransferBinaryIn(PLoadStream, &value);','traits.TransferBinaryIn(*PLoadStream, value);'),
('template <class T> struct CRetailVector {\n','namespace std {\ntemplate <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector { public:\n'),('void resize(unsigned long n, const T& x);','void resize(unsigned int n, const T& x);'),
('    T& operator[](unsigned long i) { return *(begin() + i); }\n};\n','    T& operator[](unsigned long i) { return *(begin() + i); }\n};\n}\n'),('CRetailVector<CRegion> Regions;','std::vector<CRegion>   Regions;'))
ed(S,'00445cb0',('''struct CInputPointer {                                  // CCountedPointer<CInputTypeBase const>
    const CInputTypeBase* Data;
    void*                 Info;
};
struct SControlEntry {                                  // pair<EGameAction, CCountedPointer<CInputTypeBase const>>
    EGameAction   first;
    CInputPointer second;
};
''','''#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#include "engine/CVectorMap.h"
typedef CCountedPointer<const CInputTypeBase> CInputPointer;
typedef std::pair<EGameAction, CInputPointer> SControlEntry;
'''),('''struct CControlMap {                                    // CVectorMap<EGameAction, CCountedPointer<...>, CKeyPairCompareLess<...>>
    SControlEntry* _M_start;
    SControlEntry* _M_finish;
    SControlEntry* _M_end_of_storage;
    unsigned char  Compare;
    bool           Dirty;
    unsigned char  _pad[2];
    const SControlEntry* LowerBound(const EGameAction& key) const;   // 0x00447C80
    const SControlEntry* UpperBound(const EGameAction& key) const;   // 0x00447CE0
''','''struct CControlMap : CVectorMap<EGameAction, CInputPointer> {                 // the lookups are the map's own; EqualRange is expanded in the caller
'''))
new(S,'0045bcf2','''// std::vector<unsigned long>::_M_allocate_and_copy<const unsigned long*>(unsigned int n, const unsigned long* first, const unsigned long* last) -- malloc n words (none for zero), copy [first, last) into them, return the new block
// Leaf: ??$_M_allocate_and_copy@PBK@?$vector@KV?$allocator@K@std@@@std@@IAEPAKIPBK0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045BCF2, `ret 0Ch`; thiscall (this is not used); size TU with frame pointer, the tag temporary is homed in the high byte of n's slot.
// Name: the STLport 4.6 form of this body; vector<unsigned long>::operator= 0x0045BC09 calls it under this name.
// Callees: malloc 0x00BFEA0E, std::__uninitialized_copy<const unsigned long*, unsigned long*>(..., const __true_type&) 0x0045BCC1 (__fastcall).
#include "fable_compiler.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
extern "C" void* __cdecl malloc(unsigned int size);
namespace std {
struct __true_type { FABLE_FORCEINLINE __true_type() { } };
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
protected:
    template <class _ForwardIterator> _Tp* _M_allocate_and_copy(unsigned int __n, _ForwardIterator __first, _ForwardIterator __last)
    {
        _Tp* __result = __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0;
        __uninitialized_copy(__first, __last, __result, __true_type());
        return __result;
    }
};
template unsigned long* vector<unsigned long>::_M_allocate_and_copy<const unsigned long*>(unsigned int, const unsigned long*, const unsigned long*);
}
''')
new(S,'0045cc79','''// CAppearanceModifierGraphics& CAppearanceModifierGraphics::operator=(const CAppearanceModifierGraphics& other) -- assign the array of graphic entries (STLport's vector operator= expanded)
// Leaf: ??4CAppearanceModifierGraphics@@QAEAAV0@ABV0@@Z
// Flags: /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CC79.
// Name: PDB name (compiler-generated there); CAppearanceModifierDef::operator= 0x0045CC04 assigns MorphGraphics through it.
// Callees: vector<CEntry>::_M_allocate_and_copy 0x0045CD9B, vector<CEntry>::_M_clear 0x0045CDE2.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
typedef CAppearanceModifierGraphics::CEntry CGraphicEntry;
namespace std {
template<> void vector<CGraphicEntry>::_M_clear();           // 0x0045CDE2, called out of line
// STLport 4.6 stl/_vector.c operator=, the text of stlport/fable_containers.h; Fable.exe has it expanded in this function.
template<> FABLE_FORCEINLINE vector<CGraphicEntry>& vector<CGraphicEntry>::operator=(const vector<CGraphicEntry>& x) {
    if(&x!=this) {
        const size_type xlen=x.size();
        if(xlen>capacity()) {
            CGraphicEntry* tmp=_M_allocate_and_copy(xlen,(const CGraphicEntry*)x._M_start+0,(const CGraphicEntry*)x._M_finish+0);
            _M_clear();
            this->_M_start=tmp;
            this->_M_end_of_storage._M_data=this->_M_start+xlen;
        } else if(size()>=xlen) {
            CGraphicEntry* i=__copy_ptrs((const CGraphicEntry*)x._M_start+0,(const CGraphicEntry*)x._M_finish+0,(CGraphicEntry*)this->_M_start,_IsPODType());
            _Destroy(i,this->_M_finish);
        } else {
            __copy_ptrs((const CGraphicEntry*)x._M_start,(const CGraphicEntry*)x._M_start+size(),(CGraphicEntry*)this->_M_start,_IsPODType());
            __uninitialized_copy((const CGraphicEntry*)x._M_start+size(),(const CGraphicEntry*)x._M_finish+0,this->_M_finish,_IsPODType());
        }
        this->_M_finish=this->_M_start+xlen;
    }
    return *this;
}
}
CAppearanceModifierGraphics& CAppearanceModifierGraphics::operator=(const CAppearanceModifierGraphics& other)
{
    static_cast<std::vector<CEntry>&>(Graphics) = other.Graphics;
    return *this;
}
''')
new(S,'0045cde2','''// std::vector<CAppearanceModifierGraphics::CEntry>::_M_clear() -- release the storage when there is one
// Leaf: ?_M_clear@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CDE2, 14 bytes. Callee: free 0x00BFEA14.
// Name: the STLport 4.6 form of this body; the only caller is the grow arm of CAppearanceModifierGraphics::operator= 0x0045CC79. The same template function as row 0x00433040.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
template void std::vector<CAppearanceModifierGraphics::CEntry, std::allocator<CAppearanceModifierGraphics::CEntry> >::_M_clear();
''')
new(S,'0042d45d','''// std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString& key) -- STLport 4.6 _map.h: lower_bound, insert (key, null counted pointer) when absent, return the value
// Leaf: LEAF
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042D45D, length 118 bytes, `ret 4` after `leave`; size-optimised TU.
// Name: the map type of all three PDB name sets (CManager::BastardChildren); callers: NUISystem::CManager::CreateMenuEntryComponent (0x004284D4, 0x004284F3, 0x00428511, 0x00428671).
// Callees: _M_lower_bound 0x0042AE58, less<CCharString>::operator() 0x0042AAB3, pair<const CCharString, CCountedPointer<CComponent> > constructor 0x00429F9C,
//   insert(iterator, const value_type&) 0x0042D2A9, CCountedPointer<CComponent>::ReleaseData 0x004291DE, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
template CCountedPointer<NUISystem::CComponent>& std::map<CCharString, CCountedPointer<NUISystem::CComponent> >::operator[](const CCharString&);
'''.replace('LEAF',[l for l in open('want.tsv')][0][:0]+'??A?$map'))
hd(S,'engine/CGamePlayerInterface.h',('''class CGamePlayerInterface {
#ifdef FABLE_RETAIL_COMBAT_INPUT_PASS26
''','''class CGamePlayerInterface {
#ifdef FABLE_RETAIL_CGAMEPLAYERINTERFACE_REAPPLYCONTROLSCHEME_DECL
    // Opt-in (row 0x00407370 CUserProfileManager::ApplyValues): ?ReapplyControlScheme@CGamePlayerInterface@@QAEXXZ in all three PDB name sets. Declaration only.
public: void ReapplyControlScheme();                                     // 0x00447390
#endif
#ifdef FABLE_RETAIL_COMBAT_INPUT_PASS26
'''),base='head')
ed(S,'00407370',('''struct CRenderer {
    unsigned char _pad00[0xb4];
    float         Gamma;                                    // +0xb4
};
struct CRendererPtr {                                       // a counted pointer with the safe-bool conversion
    CRenderer* Data;
    typedef void (CRendererPtr::*bool_type)() const;
    void true_value() const;                                // 0x0040D870
    operator bool_type() const { return Data ? &CRendererPtr::true_value : 0; }
    CRenderer* operator->() const { return Data; }
};
struct CPlayerObject {
    void Refresh();                                         // 0x00447390
};
''','''#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_BOOL                       // the safe-bool member is get() 0x0040D870
#include "boost/scoped_ptr.h"
#define FABLE_RETAIL_CDISPLAYENGINE_SETGAMMARAMP
#include "engine/CDisplayEngine.h"
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_REAPPLYCONTROLSCHEME_DECL
#include "engine/CGamePlayerInterface.h"                   // ReapplyControlScheme 0x00447390
'''),('CPlayerObject* Object;','CGamePlayerInterface* PlayerInterface;'),('CRendererPtr    Renderer;','boost::scoped_ptr<CDisplayEngine> PDisplayEngine;'),('CMainGameComponent::Get()->Renderer)','CMainGameComponent::Get()->PDisplayEngine)'),
('Renderer->Gamma = GammaNewProfile;','PDisplayEngine->SetGammaRamp(GammaNewProfile);'),('Renderer->Gamma = Gamma;','PDisplayEngine->SetGammaRamp(Gamma);'),('GetMainPlayer().Object->Refresh();','GetMainPlayer().PlayerInterface->ReapplyControlScheme();'))
