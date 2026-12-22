// public: void __thiscall std::_List_base<class CCountedPointer<class CTCScriptedControl::CActionBase>, class std::allocator<class CCountedPointer<class CTCScriptedControl::CActionBase>>>::clear(void)
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCActionBase@CTCScriptedControl@@@@V?$allocator@V?$CCountedPointer@VCActionBase@CTCScriptedControl@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00719280; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x00719C70 (CTCScriptedControl::~CTCScriptedControl) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?clear@CRetailList_CountedPointer@@QAEXXZ.
// Model: the caller 0x00719C70's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at e3b1f7526e).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x007193A0 binds this address as ?clear@list_T_007193a0@std@@QAEXXZ
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void __cdecl free(void* block);
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                                 
#include "engine/CCountedPointer.h"                         
namespace std {
template <class _Tp> class allocator {
public:
    allocator() { }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
struct _List_node_base {
    _List_node_base* _M_next;                               
    _List_node_base* _M_prev;                               
};
template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;                                            
};
template <class _Tp, class _Alloc>
class _List_base {
public:
    typedef _List_node<_Tp> _Node;
    typedef allocator<_Node> _Node_allocator_type;
    ~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }
    void clear();
protected:
    _STLP_alloc_proxy<_Node*, _Node, _Node_allocator_type> _M_node;    
};
template <class _Tp, class _Alloc>
void _List_base<_Tp, _Alloc>::clear()
{
    _List_node<_Tp>* __cur = (_List_node<_Tp>*)this->_M_node._M_data->_M_next;
    while (__cur != this->_M_node._M_data) {
        _List_node<_Tp>* __tmp = __cur;
        __cur = (_List_node<_Tp>*)__cur->_M_next;
        _Destroy(&__tmp->_M_data);
        this->_M_node.deallocate(__tmp, 1);
    }
    this->_M_node._M_data->_M_next = this->_M_node._M_data;
    this->_M_node._M_data->_M_prev = this->_M_node._M_data;
}
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> {
public:
    ~list() { }
};
}
class CBaseObject;
class CBaseObjectPointer;
class CCharString;
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
enum EScriptAIPriority;
enum EConversationAttitude;
class CScriptGameResourceObjectScriptedThing;
class CTCScriptedControl : public CTCBase {                 
public:
    class CActionBase;                                      
    CTCScriptedControl(CThing& thing);                      
    virtual void OnDie();                                   
    virtual void OnKill();                                  
    virtual ETCInterfaceType GetInterfaceType() const;      
    virtual CCharString GetClassTypeName() const;           
    CIntelligentPointer<CScriptGameResourceObjectScriptedThing>   PScriptHandleImp;    
    std::list<CCountedPointer<CActionBase> >                      PActionList;         
    bool                                                          Locked;              
    EScriptAIPriority                                             ScriptAIPriority;    
    std::list<std::pair<long, EConversationAttitude> >            AttitudeTags;        
};
FABLE_STATIC_ASSERT(sizeof(CTCScriptedControl) == 0x24);

template void std::_List_base<CCountedPointer<CTCScriptedControl::CActionBase>, std::allocator<CCountedPointer<CTCScriptedControl::CActionBase> > >::clear();
