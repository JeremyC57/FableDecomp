// Leaf: ?AddGossipFactions@CTCAIScratchpad@@SIXVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL

#include "fable_string.h"
#include "stlport/fable_containers.h"

#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPFACTIONS
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPVILLAGES
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"


#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std {

template<> inline void __fastcall _Destroy(CCharString* first, CCharString* last) { for (; first != last; ++first) _Destroy(first); }

template<class I, class O>
FABLE_FORCEINLINE O copy(I first, I last, O out)
{
    for (ptrdiff_t n = last - first; n > 0; --n, ++first, ++out)
        *out = *first;
    return out;
}

template<class I, class O>
FABLE_FORCEINLINE O uninitialized_copy(I first, I last, O out)
{
    O current = out;
    for (; first != last; ++first, ++current)
        _Construct(current, *first);
    return current;
}

template<> vector<CCharString>& vector<CCharString>::operator=(const vector<CCharString>& other)
{
    if (&other != this) {
        unsigned int n = other.size();
        if (n > capacity()) {
            CCharString* fresh = _M_allocate_and_copy(n, (const CCharString*)other._M_start, (const CCharString*)other._M_finish);
            _M_clear();
            this->_M_start = fresh;
            this->_M_end_of_storage._M_data = this->_M_start + n;
        } else if (size() >= n) {
            CCharString* i = copy((const CCharString*)other._M_start, (const CCharString*)other._M_finish, this->_M_start);
            _Destroy(i, this->_M_finish);
        } else {
            copy((const CCharString*)other._M_start, (const CCharString*)other._M_start + size(), this->_M_start);
            uninitialized_copy((const CCharString*)other._M_start + size(), (const CCharString*)other._M_finish, this->_M_finish);
        }
        this->_M_finish = this->_M_start + n;
    }
    return *this;
}
}

#pragma optimize("",on)
void FABLE_FASTCALL CTCAIScratchpad::AddGossip(CCharString name){std::map<CCharString,std::vector<CCharString> >::iterator it=Gossip.find(name);if(it==Gossip.end())Gossip[name]=std::vector<CCharString>();}
void FABLE_FASTCALL CTCAIScratchpad::AddGossipVillages(CCharString name){std::map<CCharString,std::vector<CCharString> >::iterator it=GossipVillages.find(name);if(it==GossipVillages.end())GossipVillages[name]=std::vector<CCharString>();}
void FABLE_FASTCALL CTCAIScratchpad::AddGossipFactions(CCharString name){std::map<CCharString,std::vector<CCharString> >::iterator it=GossipFactions.find(name);if(it==GossipFactions.end())GossipFactions[name]=std::vector<CCharString>();}