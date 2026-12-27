// CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value, const EHeroTrainingStatus& defaultValue) -- CRC-check the key, then by mode: text load (optionally seeding the default first), text save, binary load through CPersistTraits<EHeroTrainingStatus>, binary save of the status as a long; any other mode just takes the default
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00580371, length 150 bytes.
// Leaf: ??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@ABW41@@Z
// One of two byte-identical instantiations in different modules (0x00580371 and 0x005CC1E8; only the callees and the
// wrapper vtable differ); this one is called from 0x005806D6 (the two-argument Transfer<EHeroTrainingStatus> 0x005806C4).
// Identity (PLAN3 K03, n14 Q5-6): T = EHeroTrainingStatus, not CDefIndex (0x005CC1E8 is the CDefIndex instance). Retail RTTI of
// the wrapper vtable this row stores, 0x0124F2F4, is .?AV?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@;
// Ego_r.pdb spells the instance ??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@ABW41@@Z.
// Callees: CPersistContext::CheckCRC @ 0x00404500, CDataOutputStream::WriteSLONG @ 0x00993EB0 (catalogued "WriteCBYTE"; it
// writes a long), CPersistTraits<EHeroTrainingStatus>::TransferBinaryIn @ 0x004DDF0C (Ego_r.pdb spelling), TransferObjectSaveText @ 0x009BAD60,
// TransferObjectLoadText @ 0x009BBA40; wrapper vtable 0x0124F2F4 (CPersistContext_TransferableComponent<EHeroTrainingStatus>).
// Layout: CPersistContext (Ego_r.pdb, 0x2c bytes): UseDefaults +0x14, Mode +0x18, PLoadStream +0x24, PSaveStream +0x28;
// EHeroTrainingStatus is a 4-byte enum.
// Shape: frame-pointer size TU (`#pragma optimize("y", off)` + `("s", on)`); a switch over cases 0..3 in source order lowers
// to `sub eax,0 ; je ; dec ; je ...` with the default arm first and the cases in reverse; the empty traits object of case 2
// lives in the value argument's slot (`lea ecx,[ebp+0Ch]` after the value is pushed); the 8-byte frame is the
// TransferableComponent wrapper {vtable, value*}; `ret 0Ch`.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/EHeroTrainingStatus.h"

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

template void CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value, const EHeroTrainingStatus& defaultValue);