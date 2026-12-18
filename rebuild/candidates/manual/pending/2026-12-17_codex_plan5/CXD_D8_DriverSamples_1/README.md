# CXD_D8_DriverSamples_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

The pending checker accepted 17 decisions. The tracker showed a split for each of these records. These decisions need to land with the shared libpk/CCustomDriver.h models, their factories and the relevant sample lifetime rows. There is no local build, gate or header claim.

## Placement

Use the existing CSample, CStreamedSample, CMemorySample and CDriver declarations from CCustomDriver.h. The constructor in 00c1d880 accepts the format by const reference because it forwards that argument unchanged to the base constructor. Update the factory at 00c0e700 to construct CStreamedSample from the supplied format. Its current proxy creates a CSample directly. The base constructor at 00c1eaa0 remains a separate method.

The 012b32a0 table belongs to the streamed sample. Its size is 0x24 and its position is at +0x20. The 012b33c0 table belongs to a separate 0x2c-byte buffered sample. Slot 3 distinguishes the two implementations. The stream load handler passes a sample key, the 0x24-byte header size and a compression flag to the buffered sample factory. Coordinate CBufferedSample with 00c1e110 and 00c1e180.

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c1d7d0 | `?GetAlignedPosition@CStreamedSample@@QAEKXZ` | The offset at +0x20 minus the stream block prefix gives the aligned position. Reconcile the timer proxy in 00c1d820. |
| 00c1d810 | `?GetReadLength@CStreamedSample@@QAEKXZ` | Keep the read length self. Correct the timer label in 00c1d8c0 and check 00c1d950. Do not restore the prior GetCurrentFrame proposal. |
| 00c1d850 | `?GetBlockCount@CStreamedSample@@QAEKXZ` | Keep the block count self and replace the timer proxy in 00c1d8c0. Check 00c1d950 with this group. |
| 00c1d880 | `??0CStreamedSample@@QAE@PAVCScriptHost@@KABUCAudioFormat@@@Z` | The sample constructor at 00c1eaa0 accepts a host and a const format reference. The derived constructor forwards arguments one and three to it, installs 012b32a0 and stores argument two at +0x20. The factory 00c0e700 supplies an unsigned long offset and a pointer to the format. |
| 00c1d8b0 | `??1CStreamedSample@@UAE@XZ` | The slot 0 deleting thunk at 00c1dd30 calls this destructor. The destructor installs the streamed table then calls 00c1eb10. |
| 00c1dd50 | `??0?$PKCOneShotQueue@USFileReply@@@@QAE@XZ` | Keep the one-shot file reply queue constructor bound at 00c1df50. Reconcile its proxies at 00c1df70 and 00c32060. |
| 00c1e050 | `??0CMemorySample@@QAE@PAVCScriptHost@@PAXIABUCAudioFormat@@@Z` | Keep the memory constructor with data and byte count before the const format reference. Reconcile factory 00c0e770. |
| 00c1e080 | `??1CMemorySample@@UAE@XZ` | Keep the memory sample virtual destructor. Its deleting thunk 00c1e0f0 still uses a landscape proxy. |
| 00c1e260 | `??1CDriver@@QAE@XZ` | The host directly destroys the concrete driver in 00c0ead0. Keep the nonvirtual signature and reconcile 00c0eef0. |
| 00c1e9c0 | `?GetStreamBlockPrefix@CSample@@QAEJXZ` | Keep the stream block prefix getter used by 00c1d7d0. Reconcile 00c1e280 and inspect 00c1e300. |
| 00c1e9f0 | `?GetStreamBlockPadding@CSample@@QAEJXZ` | Keep the stream block padding getter used by 00c1d7f0. Correct the duration proxy in 00c1e280. |
| 00c1ea40 | `?Release@CSample@@QAEXXZ` | Keep the sample release method used in 00c26390. Correct the sound sample proxy in 00c25cb0 and inspect 00c26060. |
| 00c1ea80 | `?GetPaddedSize@CSample@@QAEJXZ` | Keep the signed padded size getter and reconcile the size query at 00c21780. |
| 00c1eaa0 | `??0CSample@@QAE@PAVCScriptHost@@ABUCAudioFormat@@@Z` | Use the base sample constructor taking CScriptHost and the format reference. Keep the typed binder at 00c1e050. Reconcile 00c1d880 and 00c1e110. |
| 00c1eb10 | `??1CSample@@UAE@XZ` | Keep the virtual destructor called by 00c1e080. Reconcile 00c1d8b0, 00c1e180 and 00c1ec40 with the related unwind rows. |
| 012b32a0 | `??_7CStreamedSample@@6B@` | The streamed sample constructor and destructor install the same table. Slots 0 through 2 point to 00c1dd30, 00c1d8c0 and 00c1d950. Slot 3 at 00c1d930 reports true for IsStreamed. |
| 012b33c0 | `??_7CBufferedSample@@6B@` | CStreamLoadHandler at 00c267e0 creates a sample through 00c0e7e0 with key, header size 0x24 and flag 1. The derived sample constructor 00c1e110 and destructor 00c1e180 install this table. Slot 3 reports false and slots 4 through 6 read +0x20, +0x24 and +0x28. |

Retain the existing descriptive lines. Supply new descriptive entries for 00c1d880, 00c1d8b0, 00c1dd50, 012b32a0, 012b33c0. The per-name bases are in DECISIONS.tsv. No PDB or RTTI names were found.

The file reply queue at 00c1dd50 also needs both dispatch callers reconciled with the typed mailbox construction in 00c1df50. The earlier g12 getter proposal at 00c1d810 lacked a descriptive entry. The current decision retains the registered GetReadLength spelling from the shared header.

## LEFT

The ledger holds the Receive name for 00c1da30 on its two unwind records. Resolve that ONE_ADDRESS failure before applying the corresponding mailbox changes.
