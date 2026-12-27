// CPersistContext::Transfer(const char* name, CDefIndex& value, const CDefIndex& defaultValue) -- CRC-check the key, then by mode: text load (optionally seeding the default first), text save, binary load through CPersistTraits<CDefIndex>, binary save of the index; any other mode just takes the default
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CC1E8, length 150 bytes.
// Leaf: ??$Transfer@VCDefIndex@@@CPersistContext@@QAEXPBDAAVCDefIndex@@ABV1@@Z
// Only the stream type and form of the callee 0x00452335 change (its PDB spelling).
// NF202 (2026-11-20, q12213): Leaf written in full (was the bare `Transfer`); catalog name CPersistContext::Transfer<CDefIndex> (Ego_r.pdb 0x00455979 + FableWin.pdb 0x019CE186).
// One of two byte-identical instantiations in different modules (0x00580371 and 0x005CC1E8; only the callees and the
// wrapper vtable differ); this one is called from 0x005CC312.
// Callees: CPersistContext::CheckCRC @ 0x00404500, CDataOutputStream::WriteSLONG @ 0x00993EB0 (catalogued "WriteCBYTE"; it
// writes a long), CPersistTraits<CDefIndex>::TransferBinaryIn @ 0x00452335, TransferObjectSaveText @ 0x009BAD60,
// TransferObjectLoadText @ 0x009BBA40; wrapper vtable 0x01253F18 (CPersistContext_TransferableComponent<CDefIndex>).
// Layout: CPersistContext (Ego_r.pdb, 0x2c bytes): use-defaults flag +0x14, mode +0x18, load stream +0x24, save stream +0x28;
// CDefIndex is one long.
// Shape: frame-pointer size TU (`#pragma optimize("s", on)`); a switch over cases 0..3 in source order lowers
// to `sub eax,0 ; je ; dec ; je ...` with the default arm first and the cases in reverse; the empty traits object of case 2
// lives in the value argument's slot (`lea ecx,[ebp+0Ch]` after the value is pushed); the 8-byte frame is the
// TransferableComponent wrapper {vtable, value*}; `ret 0Ch`.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFINDEX_BINARYIN_SIZE_BODY
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CDefIndex.h"
#pragma optimize("s", on)

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    switch (Mode) {
    case MODE_LOAD_TEXT: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectLoadText(name, item);
        break;
    }
    case MODE_SAVE_TEXT: {
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectSaveText(name, item);
        break;
    }
    case MODE_LOAD_BINARY: {
        CPersistTraits<T> traits;
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    }
    case MODE_SAVE_BINARY:
        PSaveStream->WriteSLONG(value);
        break;
    default:
        value = defaultValue;
        break;
    }
}

template void CPersistContext::Transfer<CDefIndex>(const char* name, CDefIndex& value, const CDefIndex& defaultValue);