#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CDefClassBase {                                  // counted def object: vptr, reference count +4
public:
    virtual ~CDefClassBase();
    long RefCount;                                      // +0x04
};
enum ENullDef { NULL_DEF };

template <class T> class CDefPointer {                  // 4 bytes: the counted def object
public:
    CDefPointer(ENullDef = NULL_DEF) : Object(0) {}
    CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) ++Object->RefCount; }
    T* Object;
};

namespace std {
template CDefPointer<CDefClassBase>& map<unsigned long, CDefPointer<CDefClassBase> >::operator[](const unsigned long&);
}
