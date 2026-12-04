#include <stdio.h>
#include <stdlib.h>
#include <new>
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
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

#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "engine/CAnimationEntry.h"
#include "engine/CDataInputStream.h"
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

// The original TransferBinaryIn compiland also contains input-stream callbacks.
// The range operations tested below never read a stream or grow the registry.
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) { abort(); }
void CDefString::TransferBinaryIn(CDataInputStream&) { abort(); }
CVectorMap<EAnimComponent,Handle> CAnimationEntry::RegisteredComponentsByType;
namespace std { template<> void vector<Entry>::reserve(unsigned int) { abort(); } }

static void require(bool ok) { if (!ok) abort(); }
int main() {
    for (unsigned n = 0; n <= 12; ++n) {
        Component component;
        {
            Handle owner(&component);
            union Storage { unsigned long alignment; unsigned char bytes[sizeof(Entry)*16]; };
            Storage firstStorage, secondStorage;
            Entry* first = reinterpret_cast<Entry*>(firstStorage.bytes);
            Entry* second = reinterpret_cast<Entry*>(secondStorage.bytes);
            for (unsigned i = 0; i < n; ++i)
                new(first+i) Entry(static_cast<EAnimComponent>(i), owner);
            require(component.GetRefCount() == long(1+n));

            Entry* end = std::__uninitialized_copy(first, first+n, second, std::__false_type());
            require(end == second+n && component.GetRefCount() == long(1+2*n));
            for (unsigned i = 0; i < n; ++i) {
                require(second[i].first == first[i].first && second[i].second.Get() == &component);
                first[i].~Entry();
            }
            require(component.GetRefCount() == long(1+n));
            for (unsigned j = 0; j < n; ++j) second[j].~Entry();

            require(component.GetRefCount() == 1);
        }
        require(released == n+1);
    }
    printf("005e0c60_TEST PASS 13 typed animation component ranges\n");
    return 0;
}
