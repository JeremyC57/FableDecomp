# CBasicString<char>::ExtendData at 009A01C0

The function returns at 009A02FB. Four alignment bytes follow. All 316 bytes and both relocations match. The independently compiled shared GFGetTopBit copy also matches the original 123-byte body at 0099FDB0. The other seven emitted members lack a registered retail address. No vtable is emitted.

Ego_d supplies the locals string_length, byte_length, aligned_length, new_data_length and pdata. FableWin at 02F65120 passes the address of pdata to AllocateDataFromDataLength. The original Align at 02F653B0 first adds three and shifts right by two, then shifts left by two. ClearStringEnd, CopyAndTerminate and DeallocateData are separate source calls there. Validate is a debug assertion path. Restoring these original helpers and the existing GFGetNextPowerOfTwo shared implementation lets VC7.1 keep the new buffer in EBP. The 312-byte packet draft instead keeps the size there.

The first 316-byte candidate called scalar operator new. Declaring the VC7.1 array overload gives the correct raw import, ??_U at 00BFEB22. The paired array deallocator ??_V resolves to 00BFEB1C. Both PDB procedures and the packet identify those imports. Four direct retail callers have complete section and relocation proofs in RESOLVED.tsv. The optimized integrated fixture links the 115-byte Append and invokes it on the separately compiled ExtendData.

The standalone, production-linked and integrated tests each pass 23,810 scenarios. These check both growth policies, alignment boundaries, old pointer retention, preservation of binary text including embedded NULs, termination, zeroed alignment slack, repeated requests, empty data and unsigned length wrap. Existing names were retained.
