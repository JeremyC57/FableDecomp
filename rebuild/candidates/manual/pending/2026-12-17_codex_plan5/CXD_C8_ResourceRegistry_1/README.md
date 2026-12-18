# CXD_C8_ResourceRegistry_1

Base: 3394cca481627981f775fa8868b7883eea35ab0f

14 proposed names and 22 dependent cleanup records. Decisions only. No source changes or verified moves.

## Evidence and coordination

The two registries are allocated in 00c14e40 and deleted in 00c14f90. The bank keeps the resource registry at +8 and the instance registry at +0x0c. The old dice-game and physical-obstruction labels conflict with the bank ownership and table layouts. The proposed owner names match the two types in CX_C8_EventScripts_1. Reconcile that kit and the related list kits before porting.

The retail list tables have 18 slots. The deleting wrapper is slot 4. Slot 16 identifies the transfer method. A separate VC7.1 declaration probe checked each decorated name. An allocator pointer follows the declaration at libpk/PKCTRRedblackTree.h for 00c194f0. Treat these as descriptive decisions and check the actual header model, member offsets and calls when applying. Do not infer template arguments from the names alone.

The index roles agree with the slot 16 transfers in CX_D8_PKCTRIndexes_1 and the cursor transfer at 00c2b6c0. The word at +0xd0 comes from the second constructor argument at 00c14e40. Keep it a long at the call boundary until a stronger source identifies it.

Pending spelling check passed for 23 decisions across both folders and 48 ledger lines. Of the 61 physical rows in the combined reservation check, these are the parked D4 dependencies for this folder. No wrapper received a decision.

| Destructor | Parked caller |
|---|---|
| 00c2a9b0 | 00c150b0 |
| 00c2b220 | 00c2b640 |
| 00c2b380 | 00c2b660 |
| 00c2b4e0 | 00c2b680 |
| 00c2b940 | 00c2ba80 |

## Decisions

- 00c2a8c0 `??0CResourceRegistry@@QAE@PAVPKCDeferredBank@@J@Z`  00c14e40 creates this object with the bank and the setup word and stores it at +8. The registry has the four typed indices at +8, +38h, +68h and +98h used by the entry and owner operations. The two settings at +CCh and +CDh are reached through bank +8.

- 00c2a9b0 `??1CResourceRegistry@@QAE@XZ`  00c14f90 deletes the bank +8 object after its instance registry. This body destroys the four matching resource indices in reverse order.

- 00c2b8f0 `??0CGridCursorList@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b4460 at 00c2a8c0 +08h. Grid cursors sorted by the float at item +4, also used by slot 16 at 012b4340. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b4460 `??_7CGridCursorList@@6B@`  Table 012b4460 at 00c2a8c0 +08h. Grid cursors sorted by the float at item +4, also used by slot 16 at 012b4340. Slots 4 and 16 contain 00c2ba80 and 00c2b6c0.

- 00c2b940 `??1CGridCursorList@@UAE@XZ`  Table 012b4460 at 00c2a8c0 +08h. Grid cursors sorted by the float at item +4, also used by slot 16 at 012b4340. The deleting wrapper 00c2ba80 calls this body, which destroys the tree at +8.

- 00c2b990 `??0CResourceSoundList@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b4268 at 00c2a8c0 +38h. Sound resources. The transfer and lookup slots are shared with 012b4388. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b4268 `??_7CResourceSoundList@@6B@`  Table 012b4268 at 00c2a8c0 +38h. Sound resources. The transfer and lookup slots are shared with 012b4388. Slots 4 and 16 contain 00c2b640 and 00c2b270.

- 00c2b220 `??1CResourceSoundList@@UAE@XZ`  Table 012b4268 at 00c2a8c0 +38h. Sound resources. The transfer and lookup slots are shared with 012b4388. The deleting wrapper 00c2b640 calls this body, which destroys the tree at +8.

- 00c2b9e0 `??0CResourceKeyIndex@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b42b0 at 00c2a8c0 +68h. Resource entries looked up by key in SetEntryValue at 00c2a300 and HasEntry at 00c2a320. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b42b0 `??_7CResourceKeyIndex@@6B@`  Table 012b42b0 at 00c2a8c0 +68h. Resource entries looked up by key in SetEntryValue at 00c2a300 and HasEntry at 00c2a320. Slots 4 and 16 contain 00c2b660 and 00c2b3d0.

- 00c2b380 `??1CResourceKeyIndex@@UAE@XZ`  Table 012b42b0 at 00c2a8c0 +68h. Resource entries looked up by key in SetEntryValue at 00c2a300 and HasEntry at 00c2a320. The deleting wrapper 00c2b660 calls this body, which destroys the tree at +8.

- 00c2ba30 `??0CResourceOwnerIndex@@QAE@PAUPKCTRAllocator@@@Z`  Table 012b42f8 at 00c2a8c0 +98h. The resource owner index used by ReleaseOwnerEntries at 00c2a640. Slot 1 sorts by owner and then address. The constructor points +4 at its embedded tree and forwards its sole argument to 00c194f0. PKCTRRedblackTree.h declares the allocator pointer.

- 012b42f8 `??_7CResourceOwnerIndex@@6B@`  Table 012b42f8 at 00c2a8c0 +98h. The resource owner index used by ReleaseOwnerEntries at 00c2a640. Slot 1 sorts by owner and then address. Slots 4 and 16 contain 00c2b680 and 00c2b530.

- 00c2b4e0 `??1CResourceOwnerIndex@@UAE@XZ`  Table 012b42f8 at 00c2a8c0 +98h. The resource owner index used by ReleaseOwnerEntries at 00c2a640. Slot 1 sorts by owner and then address. The deleting wrapper 00c2b680 calls this body, which destroys the tree at +8.
