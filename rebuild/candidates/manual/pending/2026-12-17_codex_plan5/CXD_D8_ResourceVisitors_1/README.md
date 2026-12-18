# CXD_D8_ResourceVisitors_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Scope

The resource, emitter, event and grid visitors account for 52 rows. The pending check accepted 47 decisions against 67 ledger lines, with 24 split_unknown and 23 standin addresses. The reservation check returned RESERVED_OK. Five exception cleanups inherit the parent under RP-1. No header claims, staged changes or open records in the listed units.

## Retail dispatch and destruction

Each concrete table has a callback in slot 0 and a deleting destructor in slot 1. The relative call at +3 of the deleting wrapper identifies the ordinary destructor, whose store identifies the abstract visitor table. Each abstract table starts with _purecall at 00bfea08. The wrapper in its slot 1 restores the same base table and conditionally frees the object.

| Visitor | User | Table | Slot 0 | Slot 1 | Destructor | Restored table |
|---|---|---|---|---|---|---|
| CAllocateEmitterVisitor | 00c2a7f0 | 012b4180 | 00c2a580 | 00c2ac30 | 00c2ac20 | 012b4160 |
| CAmbientEmitterUpdateVisitor | 00c36340 | 012b50d4 | 00c36230 | 00c366e0 | 00c366d0 | 012b50c4 |
| CEmitterAddCellVisitor | 00c363e0 | 012b50e4 | 00c36250 | 00c36770 | 00c36760 | 012b50c4 |
| CEmitterClearCellsVisitor | 00c36390 | 012b50dc | 00c36240 | 00c36740 | 00c36730 | 012b50c4 |
| CEmitterDeactivateVisitor | 00c2bca0 | 012b44b0 | 00c2baa0 | 00c2bef0 | 00c2bee0 | 012b44a8 |
| CEventUpdateVisitor | 00c2cb80 | 012b4664 | 00c2c740 | 00c2cd50 | 00c2cd40 | 012b465c |
| CGridBeginVisitor | 00c36e00 | 012b51d0 | 00c36c90 | 00c373a0 | 00c37390 | 012b4160 |
| CGridCursorUpdateVisitor | 00c2a7a0 | 012b4178 | 00c2a470 | 00c2abe0 | 00c2abd0 | 012b4158 |
| CGridEndVisitor | 00c36e50 | 012b51d8 | 00c36ca0 | 00c373e0 | 00c373d0 | 012b4160 |
| CGridRestartVisitor | 00c36db0 | 012b51c8 | 00c36c80 | 00c37370 | 00c37360 | 012b4160 |
| CReleaseEmitterVisitor | 00c2a840 | 012b4188 | 00c2a5a0 | 00c2ac80 | 00c2ac70 | 012b4160 |
| CSoundResourceResetVisitor | 00c2a700 | 012b4168 | 00c2a450 | 00c2ab50 | 00c2ab40 | 012b4150 |
| CSoundResourceUpdateVisitor | 00c2a750 | 012b4170 | 00c2a460 | 00c2abb0 | 00c2aba0 | 012b4150 |

The callback names follow the ambient work in package 03 and the emitter index work at 00c2baa0. The 012b4178 address is given as evidence for 00c2abd0. No additional decision is claimed at that table. The restored tables 012b4158 and 012b4160 are distinct. The first is used by the operation on the registry's grid cursor list at +8. The second is the existing CGridCursorVisitor interface in libpk/CGridCursor.h, also restored at 00c37400 by CGridFractionVisitor from libpk/CGridCursorOwners.h.

## Callers

The registry at 00c2a8c0 has a sound resource list at +38h. The 00c2a890 sequence sends the reset visitor, updates the grid, clears the flag and then sends the volume visitor. Its +98h owner index receives the allocation and release visitors. These hold the CEvent passed from 00c2c7e0 and 00c2c8f0. The event constructor at 00c38570 and release at 00c38410 establish the event type. Keep the opaque arguments used at 00c362d0 and 00c36d60 until their exact source types are confirmed.

For 00c2cb80 the +8 collection is the CEventContainer in libpk/CEventScript.h. Slot 0 at 012b4664 forwards to 00c38550. That body divides a time step by the owner rate, adjusts this by +0ch and calls CRampedParam::Update at 00c0b7b0. The new UpdateEvents and CEventUpdateVisitor names describe that path.

## Application boundary

Coordinate with the T owners, the prior ambient callbacks and the registry owners. The 00c2a890 caller is a TRUTH row. The event update target 00c38550 belongs to lane C, and 00c0b7b0 is a B pilot. No ownership is claimed there. Carry 01213575 with 00c2a700, 01213587 with 00c2a750, 012135ab with 00c2a7f0, 012135bd with 00c2a840 and 012139c9 with 00c2cb80.

## Additional address references

- 00c2a690  `??0CAllocateEmitterVisitor@@QAE@PAUCEvent@@@Z`  
  one-source:00c2a8c0 resource registry and 012b4168 through 012b4188. Installs 012b4180 and saves the argument at +4. 00c2a7f0 receives this event from the 00c2c7e0 path that constructs it with 00c38570.
- 00c2a6b0  `??0CReleaseEmitterVisitor@@QAE@PAUCEvent@@@Z`  
  one-source:00c2a8c0 resource registry and 012b4168 through 012b4188. Installs 012b4188 and saves the event at +4. 00c2a840 receives it from 00c2c8f0, reached through the CEvent release path at 00c38410.
- 00c2ab70  `??_GCSoundResourceVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b4150 restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
- 00c2ac00  `??_GCGridCursorListVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b4158 restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
- 00c2ac50  `??_GCGridCursorVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b4160 restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
- 00c2bf10  `??_GCEmitterVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b44a8 restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
- 00c2cd70  `??_GCEventVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b465c restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
- 00c36700  `??_GCAmbientEmitterVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b50c4 restores its own visitor table and conditionally frees the receiver if the low flag bit is set.
