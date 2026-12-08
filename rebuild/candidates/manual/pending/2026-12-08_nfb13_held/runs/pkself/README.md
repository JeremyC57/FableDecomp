# pkself (NFB13): identification only, nothing lands

## 0x00C19250: `??1PKCTRRedblackTree@@UAE@XZ` (virtual)
- **Bytes.** It stores vtable 0x012B2F0C. On a non-empty tree it logs ".\PKCTRRedblackTree.cpp(79) : Error: There are still items in this
  map", then frees the block at +8.
- **Virtual-ness.** Slot 14 (the last) of 0x012B2F0C is 0x00C19660, which does `call 0xC19250 ; test [esp+8],1 ; delete`: a scalar
  deleting destructor. The destructor is therefore virtual, so the spelling is UAE, not QAE.
- **Class.** It is the libpk tree whose file string it logs. libpk has no PDB, so neither spelling is in a PDB set. The name rests on the
  file string plus libpk/PKCTRRedblackTree.h (`virtual ~PKCTRRedblackTree()`).
- **Bindings today.** QAE (witness 0x00C0A160) and UAE (witness 0x00C2DBE0). Self: the made-up `??1CListNode_00c19250@@QAE@XZ`.
- **B's 0x00C2CBD0.** It binds UAE, through libpk/CEventScript.h → PKCTRRedblackTree.h, which is the right form. No ruling is needed for B.
- **Not ported: HELD H-NFB13-5.**
  - About 55 landed A rows declare a non-virtual `~PKCTRRedblackTree()` in row-local models. They are listed by
    `grep -rl PKCTRRedblackTree rebuild/src`: the CVtable012b*, CTypedContainer, CResourceMap and CSoundSystem families, among others.
  - Respelling them to UAE means a virtual destructor in each local model. That adds a vptr to models whose layout has none (a
    virtual-ness change) or moves them onto libpk/PKCTRRedblackTree.h, which is outside A's agents' header set. Its vtable order is also
    unproven: retail puts the ??_G last, while the header declares the destructor first.
  - The self row is a CString-logging body on a local CListNode model. On the libpk header it needs that header's base-class vtable order
    reconciled first.
  - RULINGS_NEEDED R-NFB13-1 asks whether this is one unit (A's family moves onto libpk/PKCTRRedblackTree.h, with a header request to B)
    or whether the local models may become virtual.

## 0x00C2C8F0: a CEventScript member taking CEvent*
- **Bytes.**
  - It takes the lock at 0x0143BB14 (helper 0x00C0FFC0 / 0x00C0FFE0).
  - It passes the event to `this->+4->+8` (0x00C2A840) and to `this->+4->+0xC` (0x00C2BD40).
  - It then deletes the event through vtable slot 3 with 1.
- **Callers.**
  - ??1CEventScript 0x00C2CC60, with ecx = this (the CEventScript), in its loop over the events.
  - 0x00C14AF4 and 0x00C38445, with ecx = event->+4 (the event's script).
  - So it is a non-virtual CEventScript member that removes the event from the script's two lists and destroys it.
- **Names.**
  - Table: `?HandleEvent@CEventScript@@QAEXPAUCEvent@@@Z` (witness 0x00C2CC60, through B's CEventScript TU).
  - Table: `?Add@CTarget_00c38410@@...` (witness 0x00C38410, made-up).
  - Table: `?Remove@CEntryList_00c14ad0@@...` (witness 0x00C14AD0, made-up).
  - Self: `?HandleBlockParryEvent@CCombat_00c2c8f0@@...` (made-up).
  - No PDB set has a CEventScript member. "HandleEvent" fits the body poorly; a remove-and-delete would rather be RemoveEvent or
    DeleteEvent.
- **Not ported: HELD H-NFB13-6.**
  - Moving the self and the two A binders onto `CEventScript::<name>(CEvent*)` needs the member declared in libpk/CEventScript.h. That is
    NFB12's pending request (1) (COORDINATION_LOG 2026-12-08), and the header is outside A's set.
  - The name is B's TU spelling: RULINGS_NEEDED R-NFB13-2.
