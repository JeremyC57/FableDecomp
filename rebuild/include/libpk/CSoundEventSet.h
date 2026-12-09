#ifndef FABLE_LIBPK_CSOUNDEVENTSET_H
#define FABLE_LIBPK_CSOUNDEVENTSET_H
#include "libpk/PKCTRList.h"
#ifdef FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#include "libpk/PKCFrallocStatic.h"
#include "libpk/CPlaybackSlot.h"
#endif
#include "libpk/CSoundEventList.h"
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#include "libpk/PKCFrallocStatic.h"
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
struct CSoundEvent;
#else
class CSoundEvent;
#endif
#endif
#include "libpk/PKCHandleBasedMemoryPool.h"
class CPooledResource;
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
struct CSoundEvent;
#else
class CSoundEvent;
#endif
#endif
struct CSoundEventManager;
// Native C22100's receiver is manager+2c and its pool is receiver+334.
// Native C26560 dispatches Add at receiver slot9; same genuine shared list protocol.
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
// R-NFB21-1 opt-in (run sndown, rows 0x00C13470 / 0x00C11D00): retail's set is a NON-polymorphic aggregate whose first MEMBER is the
// comparator list (vtable 0x012B3EC8), not a class derived from it:
//   - ~CSoundEventSet 0x00C22520 has no vptr store at entry; its only [this] stores are the tail pair 0x012B3EC8 / 0x012B1AB0 around the
//     +8 tree destructor, the inlined teardown of the first sub-object, after the members at +0x30..+0x334;
//   - the ctor 0x00C222D0 stores only 0x012B3EC8;
//   - slot 4 of 0x012B3EC8 is the list's own ??_G 0x00C25640, which calls only the 0x30-byte list destructor 0x00C25280.
// So the set's ctor / dtor are QAE (??0CSoundEventSet@@QAE@MMM@Z, ??1CSoundEventSet@@QAE@XZ, the landed spellings). The default branch
// below models the list as a base instead (debt: flipping it is a later, non-add-only change). Declarations only; the list class keeps
// its landed stand-in name (??_7CVtable_012b3ec8@@6B@, ??1CVtable_012b3ec8 0x00C25280).
#include "rebuild_abi.h"
#include <stddef.h>
struct CVtable_012b3ec8:public PKCTRList<CPooledResource> {   // 0x30 bytes, vtable 0x012B3EC8
 virtual int IsEqual(const void*,const void*)const;            // slot 0 (0x00C24D10)
 virtual int IsLess(const void*,const void*)const;             // slot 1 (0x00C24D40)
 virtual int IsKeyEqual(const void*,const void*)const;         // slot 2 (0x00C24D60)
 virtual int IsKeyLess(const void*,const void*)const;          // slot 3 (0x00C24D80)
 unsigned char Tree[0x28];                                     // +0x08 PKCTRRedblackTree (dtor 0x00C19250; class only under the pass23 macro)
};
struct CSoundEventSet {
 CVtable_012b3ec8 List;                                        // +0x000
 unsigned char Unrecovered30[0x334-0x30];                      // parameter blocks, bank arrays, resources (0x00C22520 member teardown)
 PKCHandleBasedMemoryPool Pool;                                // +0x334 (manager +0x360)
 CSoundEventSet(float,float,float);                            // 0x00C222D0
 ~CSoundEventSet();                                            // 0x00C22520 (not virtual)
};
FABLE_STATIC_ASSERT(sizeof(CVtable_012b3ec8)==0x30);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,List)==0);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT(sizeof(CSoundEventSet)==0x784);
#else
struct CSoundEventSet:public PKCTRList<CPooledResource> {
 CSoundEventSet();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
 // NF63 (round 7, row 0x00C120A0): the fixed event pool at set+0x30 (manager+0x5C; count +0x60, accessor
 // PKCFrallocStatic<CSoundEvent>::Get 0x00C13620, 0xB4-byte events), as the landed CSoundEventManager rows 0x00C123B0 / 0x00C125E0 /
 // 0x00C12680 / 0x00C12720 read it. Same 0x1C0 bytes as Unrecovered08.
 unsigned char Unrecovered08[0x28];
 PKCFrallocStatic<CSoundEvent> Events;
 unsigned char Unrecovered44[0x1c0-0x28-0x14];
#else
 unsigned char Unrecovered08[0x1c0];
#endif
 CSoundEventList ListeningEvents;
#ifdef FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
 // NativeC1C50B/C1C513 count atmanager+228; poolaccessC13700+10.
 unsigned char Unrecovered1d0[0x28];
 PKCFrallocStatic<CPlaybackSlot> Playbacks;
 unsigned char Unrecovered20c[0x128];
#else
 unsigned char Unrecovered1d0[0x164];
#endif
 PKCHandleBasedMemoryPool Pool;
 long AllocateHandle(CSoundEventManager*,long,long);
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
 // NF63 (round 7, rows 0x00C12460 / 0x00C12520): the keyed finds the manager's StopEventsWithField10 / StopEventsWithField24 repeat
 // until null (each builds a key visitor, vtable 0x012B3848 at 0x00C21FA0, and runs it through slot 10 ForEach); descriptive names
 // after their callers (libpk has no PDB). Declarations only.
 CPooledResource* FindWithField24(void*);                            // 0x00C21FA0
 CPooledResource* FindWithField10(void*);                            // 0x00C21FF0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
 // C21E20 searches child list+d8 then this via each genuine key slot17.
 CSoundEvent* FindInChildThenSelf(long);
#endif
};
#endif // FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#endif
