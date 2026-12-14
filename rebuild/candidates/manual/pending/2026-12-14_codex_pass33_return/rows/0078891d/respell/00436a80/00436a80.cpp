// Leaf: ?erase@?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@QAEPAPAVCThingMap@NThingMap@@PAPAV34@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NThingMap {class CThingMap;}
namespace std {
inline void* __fastcall __copy_trivial(const void* first, const void* last, void* result)
{
    return last == first ? result :
        static_cast<char*>(memmove(result, first, static_cast<const char*>(last) - static_cast<const char*>(first)))
            + (static_cast<const char*>(last) - static_cast<const char*>(first));
}
template<> inline vector<NThingMap::CThingMap*>::iterator
vector<NThingMap::CThingMap*>::erase(iterator first, iterator last)
{
    iterator result = static_cast<iterator>(__copy_trivial(last, this->_M_finish, first));
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
}

namespace {
typedef std::vector<NThingMap::CThingMap*> MapArray;
typedef MapArray::iterator (MapArray::*EraseRange)(MapArray::iterator,MapArray::iterator);
static EraseRange SelectEraseRange(){return &MapArray::erase;}
typedef EraseRange (*Selector)();
static Selector const& selector=&SelectEraseRange;
}
