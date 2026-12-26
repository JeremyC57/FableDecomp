// CPersistContext::Transfer(const char* name, C3DVector& value, const C3DVector& defaultValue) -- CRC-check the key, then by mode: text load (optionally seeding the default first), text save, binary load through CPersistTraits<C3DVector>, binary save; any other mode just takes the default
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004859AD, length 153 bytes.
// Leaf: ??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@ABV1@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Label correction: catalogued as Transfer<CFloatRange>, but the value is 12 bytes (`movsd` x3), the save arm calls
// CDataOutputStream::Write3DVector and the binary-in arm CPersistTraits<C3DVector>::TransferBinaryIn (0x0047CF3F, which
// reads through CDataInputStream::Read3DVector 0x009950F0): this is the C3DVector instantiation (wrapper vtable 0x01236750).
// Callees: CPersistContext::CheckCRC @ 0x00404500, CDataOutputStream::Write3DVector @ 0x00993FD0, CPersistTraits<C3DVector>
// ::TransferBinaryIn @ 0x0047CF3F (catalogued as the propagated "DoAttractToPoint"), TransferObjectSaveText @ 0x009BAD60,
// TransferObjectLoadText @ 0x009BBA40.
// Layout: CPersistContext (Ego_r.pdb, 0x2c bytes): use-defaults flag +0x14, mode +0x18, load stream +0x24, save stream +0x28.
// Shape: frame-pointer size TU (`#pragma optimize("y", off)` + `("s", on)`); a switch over cases 0..3 in source order lowers
// to `sub eax,0 ; je ; dec ; je ...` with the default arm first and the cases laid out in reverse; the 12-byte frame holds
// the traits object (case 2) and the 8-byte TransferableComponent wrapper {vtable, value*} (cases 0/1); `ret 0Ch`.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/C3DVector.h"
#pragma optimize("y", off)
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
        PSaveStream->Write3DVector(value);
        break;
    default:
        value = defaultValue;
        break;
    }
}

template void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& defaultValue);