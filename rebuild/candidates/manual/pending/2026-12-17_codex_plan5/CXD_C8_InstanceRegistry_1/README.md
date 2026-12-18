# CXD_C8_InstanceRegistry_1

Base: 3394cca481627981f775fa8868b7883eea35ab0f

9 proposed names and 11 dependent cleanup records. Decisions only. No source changes or verified moves.

## Evidence and coordination

The two registries are allocated in 00c14e40 and deleted in 00c14f90. The bank keeps the resource registry at +8 and the instance registry at +0x0c. The old dice-game and physical-obstruction labels conflict with the bank ownership and table layouts. The proposed owner names match the two types in CX_C8_EventScripts_1. Reconcile that kit and the related list kits before porting.

The retail list tables have 18 slots. The deleting wrapper is slot 4. Slot 16 identifies the transfer method. A separate VC7.1 declaration probe checked each decorated name. An allocator pointer follows the declaration at libpk/PKCTRRedblackTree.h for 00c194f0. Treat these as descriptive decisions and check the actual header model, member offsets and calls when applying. Do not infer template arguments from the names alone.

The index spellings agree with CX_D8_PKCTRVisitors_1 and the comparisons in CX_C8_EmitterIndex_2. The bank calls 00c2bca0 from 00c14dd0 on +0x0c. The visitor reaches the same emitter lifetime as the key and source indices.

Pending spelling check passed for 23 decisions across both folders and 48 ledger lines. Of the 61 physical rows in the combined reservation check, these are the parked D4 dependencies for this folder. No wrapper received a decision.

| Destructor | Parked caller |
|---|---|
| 00c2be10 | 00c15090 |
| 00c2c170 | 00c2c2d0 |
| 00c2c4d0 | 00c2c570 |

## Decisions

- 00c2bd90 `??0CInstanceRegistry@@QAE@PAVPKCDeferredBank@@@Z`  Bank constructor 00c14e40 stores this object at +0Ch. Its source and two-word key indices at +4 and +34h match CreateInstance at 00c2bb10 and the owner lookup at 00c2bc10.

- 00c2be10 `??1CInstanceRegistry@@QAE@XZ`  Bank destructor 00c14f90 deletes the +0Ch object before the resource registry. The two embedded indices are destroyed in reverse order.

- 00c2bca0 `?DeactivateEmitters@CInstanceRegistry@@QAEXXZ`  00c14dd0 visits the bank +0Ch registry on update. Its +34h key index receives visitor 012b44b0 at slot 10. That visitor calls 00c37bf0 on an emitter.

- 00c2c480 `??0CEmitterSourceIndex@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b45e8 at 00c2bd90 +04h. Emitter source index. Slot 1 orders by source then address, and 00c2bc10 searches this field by owner. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b45e8 `??_7CEmitterSourceIndex@@6B@`  Table 012b45e8 at 00c2bd90 +04h. Emitter source index. Slot 1 orders by source then address, and 00c2bc10 searches this field by owner. Slots 4 and 16 contain 00c2c570 and 00c2c310.

- 00c2c4d0 `??1CEmitterSourceIndex@@UAE@XZ`  Table 012b45e8 at 00c2bd90 +04h. Emitter source index. Slot 1 orders by source then address, and 00c2bc10 searches this field by owner. The deleting wrapper 00c2c570 calls this body, which destroys the tree at +8.

- 00c2c520 `??0CEmitterKeyIndex@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b4510 at 00c2bd90 +34h. Emitter key index. Its first four slots at 00c2c250 to 00c2c2b0 compare two-word emitter keys. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b4510 `??_7CEmitterKeyIndex@@6B@`  Table 012b4510 at 00c2bd90 +34h. Emitter key index. Its first four slots at 00c2c250 to 00c2c2b0 compare two-word emitter keys. Slots 4 and 16 contain 00c2c2d0 and 00c2c1c0.

- 00c2c170 `??1CEmitterKeyIndex@@UAE@XZ`  Table 012b4510 at 00c2bd90 +34h. Emitter key index. Its first four slots at 00c2c250 to 00c2c2b0 compare two-word emitter keys. The deleting wrapper 00c2c2d0 calls this body, which destroys the tree at +8.
