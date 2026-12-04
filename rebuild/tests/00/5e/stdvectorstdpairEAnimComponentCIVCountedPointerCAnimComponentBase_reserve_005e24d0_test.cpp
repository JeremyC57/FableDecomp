#include <stdio.h>
#include <stdlib.h>
#include <new>
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR

#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentBase.h"
static unsigned released;
void CIVCountedPointeeBase::Delete() const { ++released; }
class Component : public CAnimComponentBase {
public:
    EAnimComponent GetType() const { return ANIM_COMPONENT_COMBAT_MISC; }
    bool Initialise(CPersistContext&, const CCharString&) { abort(); return false; }
    CAnimComponentBase* Alloc() const { abort(); return 0; }
    CAnimComponentBase* Clone() const { abort(); return 0; }
    void TransferBinaryIn(CMemoryDataInputStream&) { abort(); }
    void TransferBinaryOut(CDataOutputStream&) const { abort(); }
    void SetDefaultValue() { abort(); }
};
typedef CIVCountedPointer<CAnimComponentBase> Handle;
typedef std::pair<EAnimComponent,Handle> Entry;
class ComponentVector : public std::vector<Entry> {
public:
    void Seed(const Handle& pointer, unsigned count) {
        if (!count) return;
        _M_start = _M_end_of_storage.allocate(count);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + count;
        for (unsigned i = 0; i < count; ++i) {
            new (_M_finish) Entry(static_cast<EAnimComponent>(i), pointer);
            ++_M_finish;
        }
    }
    unsigned Capacity() const { return _M_start ? _M_end_of_storage._M_data - _M_start : 0; }
};
static void require(bool cond) { if (!cond) abort(); }
int main() {
    unsigned cases = 0;
    for (unsigned count = 0; count < 12; ++count) {
        for (unsigned request = 0; request < 20; ++request) {
            Component component;
            {
                Handle held(&component);
                {
                    ComponentVector entries;
                    entries.Seed(held,count);
                    require(component.GetRefCount() == long(count + 1));
                    entries.reserve(request);
                    require(entries.Capacity() == (request > count ? request : count));
                    require(entries.size() == count);
                    for (unsigned i = 0; i < count; ++i)
                        require(entries[i].first == static_cast<EAnimComponent>(i) && entries[i].second.Get() == &component);
                }
                require(component.GetRefCount() == 1);
            }
            ++cases;
            require(released == cases);
        }
    }
    printf("005e24d0_TEST PASS %u animation component vector cases\n", cases);
    return 0;
}
