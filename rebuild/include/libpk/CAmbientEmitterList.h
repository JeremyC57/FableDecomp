#ifndef FABLE_LIBPK_CAMBIENTEMITTERLIST_H
#define FABLE_LIBPK_CAMBIENTEMITTERLIST_H
// The emitters of a resource world by their definition (constructor 0x00C364A0, member +0x14). Descriptive names (libpk has no PDB or RTTI). Each
// class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0 to 3
// the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#endif
#ifndef FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#endif
#ifndef FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#endif
#ifndef FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#endif
#ifndef FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#endif
#ifndef FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#endif
#ifndef FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#endif
#ifndef FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#endif
#ifndef FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#endif
#ifndef FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#define FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL
#endif
#ifndef FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#endif
#ifndef FABLE_RETAIL_AMBIENT_ZONE_PASS32
#define FABLE_RETAIL_AMBIENT_ZONE_PASS32
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_CAMBIENTEMITTER_LIST_KEY
#define FABLE_RETAIL_CAMBIENTEMITTER_LIST_KEY
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CAmbientEvent.h"


class CAllocationRegistry : public PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition> {   // table 0x012B5180, over 0x012B5138
public:
    CAllocationRegistry(PKCTRAllocator* allocator) : PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>(&m_tree), m_tree(allocator) { }
    virtual ~CAllocationRegistry() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CAMBIENTEMITTERLIST_H
