// CFirePoint::CFirePoint(CThing* parentThing, const CCharString& helperName, long helperIndex, long effectIndex, long resistance) -- copy the helper name, store the indices, resistance and parent, clear Burning and FireDamageAfterFrame, construct the two effect pointers
// Leaf: ??0CFirePoint@NFire@@QAE@AAVCThing@@ABVCCharString@@JJJ@Z
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ??0CFirePoint@@QAE@PAVCThing@@ABVCCharString@@JJJ@Z to the FableWin.pdb spelling
//   ??0CFirePoint@NFire@@QAE@AAVCThing@@ABVCCharString@@JJJ@Z that the landed caller(s) already bind (wrong binding: they bound a non-row
//   pick-any copy). The row emits the body from the copy owner 0x007808B0's own declarations as the pick-any COMDAT through the address-of
//   helper (rule-3 inline + address-of home); comdat_cmp IDENTICAL to 0x007808B0's copy, grade RELOCATION_MATCH.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00781200, length 89 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (out of line: fable_string.h
// would inline it, so the string is modelled locally), CBaseIntelligentPointer::CBaseIntelligentPointer()
// @ 0x00A01B10 (x2). Vtable 0x01238C6C = CIntelligentPointer (rtti-vtables.tsv).
// Identity: no vtable store and `ret 14h` = a five-argument constructor of a plain record; Ego_r.pdb
// CFirePoint (44 bytes) fits every store: HelperName +0, HelperIndex +4, EffectIndex +8, Resistance
// +0xc, Burning +0x10, FireDamageAfterFrame +0x14, PParentThing +0x18, PEffect +0x1c, PSingeEffect +0x24.
// The caller (0x00780B6E, inside the fire-point collection loop beginning 0x007808B0) builds one in a
// frame slot and pushes it into a vector of 0x2c-byte elements. The manifest label
// "CTCAvoidRegionExit::CTCAvoidRegionExit" is propagated.
// Shape: the init list in declaration order; VC interleaves the argument loads with the stores and
// shares one `xor eax,eax` between Burning and FireDamageAfterFrame.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CDEFSTRING_EQ_CHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_FORWARDER
#define FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
#define FABLE_RETAIL_CTCFLAMMABLE_FRAMEUPDATE
#define FABLE_RETAIL_CTCFLAMMABLE_FIREPOINTS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CDefString.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "engine/NFire_CFirePoint.h"
#include "engine/CFlammableDef.h"
#include "engine/CTCFlammable.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#ifdef _MSC_VER
#endif
namespace std {
typedef pair<const CCharString,long> EffectStringMapValue;
typedef _Rb_tree<CCharString,EffectStringMapValue,_Select1st<EffectStringMapValue>,
                 less<CCharString>,allocator<EffectStringMapValue> > EffectStringMapTree;
template<> inline void EffectStringMapTree::clear() {
      if(_M_node_count!=0) {
        _M_erase(static_cast<_Link_type>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left=this->_M_header._M_data;
        this->_M_header._M_data->_M_parent=0;
        this->_M_header._M_data->_M_right=this->_M_header._M_data;
        _M_node_count=0;
      }
    }
template<> inline EffectStringMapTree::~_Rb_tree() { clear(); }
template<> template<> inline _Rb_tree_node<EffectStringMapValue>*
EffectStringMapTree::_M_find<CCharString>(const CCharString& key) const
{
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    while (x!=0) {
        if (!_M_key_compare(_S_key(x),key)) { y=x; x=_S_left(x); }
        else x=_S_right(x);
    }
    if (y==this->_M_header._M_data || _M_key_compare(key,_S_key(y)))
        y=this->_M_header._M_data;
    return y;
}
}
#ifdef _MSC_VER
#endif
#ifdef _MSC_VER
#endif
#ifdef _MSC_VER
#endif
namespace std {
template<> FABLE_FORCEINLINE CDefString* FABLE_FASTCALL __uninitialized_fill_n(CDefString* first,unsigned int n,const CDefString& x,const __false_type&) { CDefString* cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur; }
template<> FABLE_FORCEINLINE CDefString* FABLE_FASTCALL __uninitialized_copy(CDefString* first,CDefString* last,CDefString* result,const __false_type&) { CDefString* cur=result;for(;first!=last;++first,++cur) _Construct(&*cur,*first);return cur; }
template<> FABLE_FORCEINLINE CDefString* allocator<CDefString>::allocate(size_t n,const void*) { return n ? static_cast<CDefString*>(malloc(n*sizeof(CDefString))) : 0; }
template<> inline void vector<CDefString>::_M_insert_overflow(iterator position,const CDefString& x,const __false_type&,size_type fillLength,bool atEnd) {
    const size_type oldSize=size();const size_type len=oldSize+(max)(oldSize,fillLength);
    CDefString* newStart=this->_M_end_of_storage.allocate(len);CDefString* newFinish=newStart;
    newFinish=__uninitialized_copy(this->_M_start,position,newStart,__false_type());
    if(fillLength==1) {_Construct(newFinish,x);++newFinish;}
    else newFinish=__uninitialized_fill_n(newFinish,fillLength,x,__false_type());
    if(!atEnd) newFinish=__uninitialized_copy(position,this->_M_finish,newFinish,__false_type());
    _M_clear();_M_set(newStart,newFinish,newStart+len);
}
}
#ifdef _MSC_VER
#endif
inline void CFlammableDef::GetAllFireHelpers(std::vector<CDefString>& helper_points) const
{
    if(false) {} else for (CFireEffectCreationSet::TContainmentMap::const_iterator it=EffectCreationSet.ContainmentMap.begin(); it!=EffectCreationSet.ContainmentMap.end(); ++it)
        helper_points.push_back((*it).first);
}
inline NFire::CFirePoint::CFirePoint(CThing& parent_thing, const CCharString& helper_name, long helper_index, long effect, long fire_resistance)
    : HelperName(helper_name), HelperIndex(helper_index), EffectIndex(effect), Resistance(fire_resistance),
      Burning(false), FireDamageAfterFrame(0), PParentThing(&parent_thing)
{
}
inline bool CFlammableDef::GetEffectAtHelperPoint(const CCharString& name,long& effect) const
{
    CFireEffectCreationSet::TContainmentMap::const_iterator it;
    if(false) {} else for(it=EffectCreationSet.ContainmentMap.begin();it!=EffectCreationSet.ContainmentMap.end();++it) {
        if(it->first == name) {
            effect=it->second;
            return true;
        }
    }
    return false;
}
inline bool CFlammableDef::GetEffectAtHelperPoint(CDefString name, long& effect) const
{
    CFireEffectCreationSet::TContainmentMap::const_iterator it = EffectCreationSet.ContainmentMap.find(name);
    if (it != EffectCreationSet.ContainmentMap.end()) {
        effect = it->second;
        return true;
    }
    return false;
}

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x00781200 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
NFire::CFirePoint* ConstructOne(CThing& a0, const CCharString& a1, long a2, long a3, long a4)
{
    return new NFire::CFirePoint(a0, a1, a2, a3, a4);
}
#pragma inline_depth()
}