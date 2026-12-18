# CXD_C8_AudioInterfaces_1

Base: afd5d52ba4660d4d822c286ba488c42077a39598

The pending decision checker accepted 30 names for audio interface tables, containers and their callers. The tracker on 3fdab94f55 showed the selected addresses open. No oracle change in the intervening commits affected these decisions. Shared classes and overlapping callers require coordinated ports. This set contains decisions only, with no build or landing claim.

## Integration

- Use the shared CTypedListBase declaration in libpk/PKCTRList.h across the list owners. The address suffix on PKCContainer appears in both the shared model and the morphable callers. Update all of them together, checking tree and array teardown and their unwind records. The tree destructor inlines the base vptr write. The separate seven-byte helper at 00c17ad0 is still used for exception cleanup.
- Keep the allocator definition in 00c19340 in its current home. The existing body there duplicates the role of 00c19610. Coordinate the strong definitions before attempting the 00c19610 port. The typed helper is also used by the PKCTROperations work.
- The PKCTRRedblackMap at file manager +0x20 stores a key and value per node. Keep its spelling separate from the polymorphic tree used by PKCTRList. Use the established DeleteFixup declaration as the node type reference.
- Reconcile the audio vector and frame streamer callers against the shared CCoda3DSource and CCodaFrameStreamer declarations. CFrameStreamer names the abstract base descriptively. Keep its six pure slots and virtual destructor in the retail order.
- Coordinate the table at 012b7b88 with the CCoda2DSource constructor and AllocateVoice port. SDK 2.10 Coda2DSource.obj section 32 identifies the class, while retail has fewer slots. SalOpenAL.obj section 19 independently identifies CSalHw beneath CSalOpenAL. Its destructor shares the seven-byte body shape of CCodaObjectBase at 00c3c830. Use the table and 01216210 unwind evidence to distinguish the two. Apply after the SalPlatform and SalOpenAL caller work.
- Apply the DirectShow table names together with the deleting wrappers at 00cab120 and 00cab6d0. The wrappers have separate owners. The additional table witnesses are the CEnumMediaTypes constructor and CMemAllocator::Alloc, whose source has a DirectShow vendor match.
- Retain registered descriptive names on the already identified Coda and SAL methods and reconcile their proxy callers. The proposed array delete at 00c33110 remains an inference from the two sets of cleanup callers.

## Decisions

- **00c09890**  `??_GCTypedListBase@@UAEPAXI@Z`  
  Slot 4 of 012b1ab0 restores the shared root table and conditionally frees the list.
- **00c167b0**  `??0?$PKCAutoDeleteArray@G@@QAE@XZ`  
  The wide string path uses wcslen and copies two-byte elements including the terminator. Keep the unsigned short array constructor and reconcile the audio callers.
- **00c17ad0**  `??1PKCContainer@@UAE@XZ`  
  The seven-byte function restores 012b2db0. Unwind records 01211ffb, 012120ac and 01214288 cover the morphable, tree and array lifetimes. Use the virtual base destructor.
- **00c17af0**  `??_GPKCContainer@@UAEPAXI@Z`  
  Slot 14 of 012b2db0 restores the container interface table before testing the deleting flag.
- **00c17b70**  `?MoveAllItems@@YIXPAXPAVPKCContainer@@1@Z`  
  Morphs at 00c17be0 and 00c18870 pass owner in ECX, source in EDX and destination on the stack. Slots 4, 5, 6, 10 and 11 reserve room and move the items. Preserve the fastcall signature with the shared interface name.
- **00c19610**  `?FreeAndClear@PKCTRAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z`  
  The typed red-black tree removal helper frees through the allocator, then clears the supplied node pointer. Keep the pointer-to-pointer signature from 00c19340. Coordinate ownership of the helper copy there.
- **00c1b200**  `?RotateLeft@PKCTRRedblackMap@@QAEXPAUPKCTRRedblackMapNode@@@Z`  
  Use the left rotation on PKCTRRedblackMapNode already called by DeleteFixup. Reconcile InsertFixup at 00c1b470.
- **00c1b250**  `?RotateRight@PKCTRRedblackMap@@QAEXPAUPKCTRRedblackMapNode@@@Z`  
  Use the right rotation on PKCTRRedblackMapNode already called by DeleteFixup. Reconcile InsertFixup at 00c1b470.
- **00c1b470**  `?InsertFixup@PKCTRRedblackMap@@QAEXPAUPKCTRRedblackMapNode@@@Z`  
  Insertion 00c1b720 passes the new node to rebalance the map using 00c1b200 and 00c1b250. Use the same node and owner as DeleteFixup.
- **00c1b720**  `?Insert@PKCTRRedblackMap@@QAEJPBKPBQAX@Z`  
  The file manager at 00c1a510 inserts by unsigned long key with a pointer value. Keep the exact const key and value-pointer parameters and long result on the shared map.
- **00c2ebc0**  `??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z`  
  The four-byte element accessor returns a reference to unsigned long in the typed caller. The matching Resize operation at 00c31810 uses the same array specialization.
- **00c33110**  `??_VCCodaObjectBase@@SAXPAX@Z`  
  The SDK array delete and scalar delete both jump to CodaFree. The registered 00c33100 identification uses scalar constructor cleanups, leaving this second jump as the inferred array delete. The bytes alone cannot distinguish them.
- **00c41380**  `?SetVelocity@CCoda3DSource@@QAEXABVCCodaVector@@@Z`  
  Keep the vector reference signature used by 00c41c40 and reconcile the proxy at 00c34010.
- **00c413e0**  `?SetConeDirection@CCoda3DSource@@QAEXABVCCodaVector@@@Z`  
  Keep the vector reference signature used by 00c41c40 and reconcile the proxy at 00c34140.
- **00c493e0**  `??1CFrameStreamer@@UAE@XZ`  
  Unwind cleanup of the frame streamer restores 012b80ac. Use the descriptive name of the abstract base whose destructor occupies slot 6.
- **00c493f0**  `??_GCFrameStreamer@@UAEPAXI@Z`  
  The deleting destructor in slot 6 writes the frame streamer interface table and tests the low flag before freeing.
- **00c4cf40**  `??1CCodaObject@@UAE@XZ`  
  The registered destructor unlinks the object and restores the base table. Reconcile 00c3cec0, 00c3cf40 and their cleanup spellings.
- **00c4d740**  `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z`  
  Keep the unsigned char pointer of the SDK inline AL resolver. Reconcile 00c55980 and the other AL callers.
- **00c557f0**  `??1CSalHw@@UAE@XZ`  
  The CSalHw destructor restores the CCodaObjectBase table. Deleting slot 0 at 012b8b50 calls it. Nine pure slots followed by ProcessStart and ProcessEnd match the SDK base. EH 01216210 covers 00c55cd0, the derived CSalOpenAL constructor.
- **00c698a0**  `??1CCombFilter@@UAE@XZ`  
  Retain the registered virtual destructor used by 00c6a650 and reconcile the cleanup at 00c699f0.
- **00c6cac0**  `??1CSalRenderPanDelay@@UAE@XZ`  
  The SSE2 and MMX destructors 00c554e0 and 00c55570 call this shared base destructor. Reconcile 00c6d350.
- **00c6da30**  `??1CSalRenderPan@@UAE@XZ`  
  The SSE2 and MMX destructors 00c55510 and 00c555a0 call this shared base destructor. Reconcile 00c6e1d0.
- **00c6e780**  `??1CSalRenderDisable@@UAE@XZ`  
  The SSE2 and MMX destructors 00c55540 and 00c555d0 call this shared base destructor. Reconcile 00c6ecb0.
- **012b1ab0**  `??_7CTypedListBase@@6B@`  
  The shared list root has four pure comparator slots and its deleting destructor at slot 4. The table recurs in teardown of every typed list, including 00c0a160.
- **012b2db0**  `??_7PKCContainer@@6B@`  
  The container interface has fourteen pure slots and a deleting destructor in slot 14. The tree and array restore it at 00c19250 and 00c32bf0. Drop the address suffix from the shared PKCContainer spelling.
- **012b5868**  `??_7CCodaObjectBase@@6B@`  
  The one-slot table contains 00c3c840. The registered base destructor 00c3c830 and the CSalHw destructor 00c557f0 restore it.
- **012b7b88**  `??_7CCoda2DSource@@6B@`  
  The SDK constructor in section 32 matches 00c44580 with relocations to the base constructor at 00c42d60 and this table. The shorter retail table has AllocateVoice in slot 8 at 00c448a0.
- **012b80ac**  `??_7CFrameStreamer@@6B@`  
  Name the abstract frame streamer descriptively. Its six pure methods correspond to the six concrete operations at 012b8138, followed by a deleting destructor in slot 6.
- **012bf6bc**  `??_7CEnumMediaTypes@@6B@`  
  Constructor 00cabf70 identifies the media-type enumerator. The interface has seven methods through Clone, followed by deleting destructor 00cab120.
- **012bf6e0**  `??_7CMediaSample@@6B@`  
  The inlined sample constructor in CMemAllocator::Alloc at 00cac640 and QueryInterface in slot 0 at 00ca9000 identify the media sample. The deleting wrapper 00cab6d0 references this table.

## LEFT

Two registered destructor spellings also occur on existing unwind rows. The ledger checker rejected both. See LEFT.tsv for their addresses.

## Cleanup dependencies

- 01213c60 follows 00c2ebc0 under the assignment ledger. Carry it with the parent and check its existing unwind association.

These cleanup entries have no independent decision or verified move.
