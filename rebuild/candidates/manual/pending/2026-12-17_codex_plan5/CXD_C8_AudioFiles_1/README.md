# CXD_C8_AudioFiles_1

Base: 0ab6acb68b85a525c01acd98462766f60b37aa34

This decisions-only handback covers 31 records in groups 138 (00c1b930), 181, 217, 382, 555, 626, 628, 655, 661–663, 673, 928, 962, 964 and two revisited group 86 records. The 27 proposals cover 12 split_unknown and 15 standin records. One self query remains unresolved in LEFT.tsv. RP-1 assigns 01212440 to 00c1b8b0 and both 01214288 and 01214290 to 00c32bf0. The cleanup entries need no independent symbols. Checks against 191 ledger lines passed with RESERVED_OK.

## File implementations

These decisions supersede the two SharedT_1 LEFT entries 00c33040 and 00c330e0. Both bodies restore 012b4f38, which has four pure calls and the CAudioFile deleting destructor in slot 4. The matching declarations are in libpk/CAudioFile.h. Separate constructor and wrapper pairs identify which implementation each body belongs to.

* The default path at 00c1ac00 constructs the file through 00c32fc0, installing 012b4f4c. Its slot 4 wrapper 00c33020 calls 00c33040 at 00c33023. The other slots agree with libpk/CDefaultAudioFile.h and use the manager and file key at +4 and +8.
* The optional LHA file manager path at 00c094a0 constructs an adapter at 00c1b950. Its table 012b3224 contains Open and a deleting wrapper, matching libpk/PKCFileManager.h. Open calls 00c330a0 at 00c1b8f9. This installs 012b4f60, retaining the external file at +4 and the adapter owner at +8. Slot 4 calls 00c330c0, which calls 00c330e0 at 00c330c3. Close uses that same owner to destroy the handle at 00c3305f.

The file manager and default file constructors 00c1b950 and 00c32fc0 are lane A. Deleting wrappers 00c1b970, 00c33020 and 00c330c0 are parked D4. The coordinator will need to reconcile these bindings and the existing CVtable_012b4f60.h stand-in during a source port.

## Array and audio bindings

PKCTRMorphable constructs the array through 00c32ba0. Table 012b4e80 slot 14 calls the destructor via 00c32f10. Its lookup slots distinguish value and key comparison through the four CTypedListBase operations in libpk/PKCTRList.h. Coordinate 00c32470, 00c324b0, 00c322e0 and 00c32cd0 together because the local CUnprovenArrayComparator copies affect the declarations. The index and table lookup proposals also cover the shared array operations 00c324f0 and 00c327b0.

GameCODA 2.10 CODAApi.lib ApiGlobal section 69 matches the three-byte disabled debug call. The bootstrap call at 00c1c1eb contributes the placement and argument evidence. The SetHeadroom and ListenerSetVelocity matches are structural. ApiGlobal sections 128 and 134 show the paired method and wrapper. Retail 00c336f0 reaches the platform at context +4, then 00c336b0 uses hardware +1d4h slot 7 or the output mixer +58h. ApiListener section 25 matches the two-argument dispatch at 00c338f0 to 00c404a0, between the related listener operations. Slot 0 at 012b4f84 and the reverse walk through 00c331a0 identify the CSalBuffer vector deleting wrapper.

The sample path at 00c267e0 uses a pooled 24h-byte header. Its calls at 00c268df and 00c269af distinguish the five-word CAudioFormat for buffered sample creation from the separately initialized CSoundPlayParameters. Both have existing libpk declarations. This handback provides naming evidence only. It changes no caller, header or gate state.

## Additional address references

- 00c32160  `?FindValueIndex@PKCTRArray@@QAEHPAVCTypedListBase@@PBXPAH@Z`  
  one-source:00c32484 value lookup and libpk/PKCTRList.h. The array lookup at slot 7 searches ordered entries with comparator slots 0 and 1. The same helper is used by Remove at 00c32392 and Add at 00c32d83. Keep the index and found outputs from the common caller declaration.
- 00c32220  `?FindKeyIndex@PKCTRArray@@QAEHPAVCTypedListBase@@PBXPAH@Z`  
  one-source:00c324c4 key lookup and libpk/PKCTRList.h. The array lookup at slot 8 uses the companion binary search with key comparison slots 2 and 3. CTypedListBase provides the four comparator operations shared by the two searches.
- 00c32f40  `?GetSize@CDefaultAudioFile@@UAE_NPAK@Z`  
  one-source:libpk/CDefaultAudioFile.h and 012b4f4c slot 0. The default handle uses the file manager at +4 and unsigned key at +8 to query size. The result goes to the caller's unsigned long pointer.
- 00c32f60  `?Read@CDefaultAudioFile@@UAE_NKJPAX000@Z`  
  one-source:libpk/CDefaultAudioFile.h and 012b4f4c slot 1. The handle multiplies count by the unit size from slot 2 and calls the manager's queued read at 00c1a110 with the file key and four pass-through arguments.
- 00c33000  `??_GCAudioFile@@UAEPAXI@Z`  
  compiler. The base table 012b4f38 contains four pure calls and this deleting destructor at slot 4. It reinstalls 012b4f38 and conditionally deletes the file. Both concrete destructors restore that table.
- 00c33050  `?Close@CAudioFileAdapter@@UAEXXZ`  
  one-source:012b4f60 slot 3 and libpk/CVtable_012b4f60.h. This dispatches Close through slot 3 on the external object at +4 then hands itself to its manager at +8 for destruction at 00c3305f.
- 00c33070  `?GetSize@CAudioFileAdapter@@UAE_NPAK@Z`  
  one-source:012b4f60 slot 0 and libpk/CAudioFile.h. The external adapter forwards the size pointer to the object at +4. It occupies the same interface position as 00c32f40 in the default handle.
- 00c33080  `?Read@CAudioFileAdapter@@UAE_NKJPAX000@Z`  
  one-source:012b4f60 slot 1 and libpk/CVtable_012b4f60.h. The external file receives the count, reserved word and four arguments directly. The signature agrees with the pure Read slot and 00c32f60 in the default implementation.
- 00c33090  `?GetUnitSize@CAudioFileAdapter@@UAEKXZ`  
  one-source:012b4f60 slot 2 and libpk/CAudioFile.h. The handle returns the external file's read unit through slot 2. Its default counterpart at 00c32f30 queries the file manager.
- 00c33330  `??_ECSalBuffer@@UAEPAXI@Z`  
  compiler. Slot 0 of 012b4f84 is this vector deleting destructor. Array construction pairs 00c3c660 and 00c331a0. The wrapper selects the reverse walk or a single call at 00c3336a and tests the free flag. The destructor calls CSalBuffer::Release at 00c331cb.
- 00c333e0  `_CODA_DebugSetMessages@4`  
  sdk:vendor signature. GameCODA ApiGlobal section 69 matches the three-byte release no-op. The audio bootstrap 00c1c1a0 passes zero at 00c1c1eb before creating the context. This matches the SDK debug-message switch in the global API block.
- 00c356f0  `?GetFormat@CSampleHeader@@QBEJPAUCAudioFormat@@K@Z`  
  one-source:00c268df pooled sample header and libpk/CAudioFormat.h. The caller passes its sample size and the address of a five-word format block. This identifies length at +0, channels and codec at +0ch and +0eh and sample rate at +10h. The result feeds 00c0e7e0 CreateBufferedSample.
- 00c35770  `?FillPlayParameters@CSampleHeader@@QBEJAAUCSoundPlayParameters@@@Z`  
  one-source:00c269af and libpk/CSoundPlayParameters.h. The same 24h-byte pooled sample header supplies gain, pitch and group fields. The caller initializes the parameter record through 00c1bd10 and passes it by address. The shared header confirms the struct tag and reference form.
