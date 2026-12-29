// CPersistContext::Transfer<CIntelligentPointer<CThing>>(const char* name, CIntelligentPointer<CThing>& value, const CIntelligentPointer<CThing>& defaultValue) -- persist one thing pointer: CRC-check the key, then by mode reset to the default, binary save / load through CPersistTraits, text save, or text load (seeding the default first when asked)
// Leaf: ??$Transfer@V?$CIntelligentPointer@VCThing@@@@@CPersistContext@@QAEXPBDAAV?$CIntelligentPointer@VCThing@@@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C9A10, 264 bytes + 20-byte jump table, `ret 0Ch`. Called from 0x006C9CB5.
// Callees: CPersistContext::CheckCRC 0x00404500, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   ~CBaseIntelligentPointer 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90,
//   CIntelligentPointer<CThing>::operator= 0x004A9760 (out-of-line copy, catalogued for CThingCreatureBase),
//   CPersistTraits<CIntelligentPointer<CThing>>::TransferBinaryOut 0x006C52D0 / TransferBinaryIn 0x006C8780,
//   TransferObjectSaveText 0x009BAD60, TransferObjectLoadText 0x009BBA40 (wrapper vtable 0x0125E9D0).
// Shape: the closed-enum switch template of the landed enum instantiations (0x00EB65A0): `default: __assume(0)`, case
//   bodies in source order 4,3,2,1,0. The traits object (`CIntelligentPointer<CThing> DefaultVal`, 8 bytes: out-of-line base
//   ctor, then the derived vtable 0x01238C6C) is built once before the jump and destroyed on every exit through the
//   implicit derived destructor (base destructor only). The reset arm is the explicit GetPItem/SetPItem copy and the
//   text-load arm calls the out-of-line operator= 0x004A9760; that arm ends in `return` (not `break`), which keeps the
//   shrink-wrapped ebx saved across the traits destructor (`pop ebx` after it, as retail).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS_CINTELLIGENTPOINTER_CTHING_BINARY
#define FABLE_RETAIL_CPERSISTTRAITS_CINTELLIGENTPOINTER_CTHING_BINARYOUT_DECL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
class CThing;
#include "engine/CIntelligentPointer.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext::Transfer(const char* name, T& value, const T& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<T> traits;
    switch (Mode) {
    case MODE_CLEAR: {
        CBaseObject* item = defaultValue.GetPItem();
        value.SetPItem(item);
        break;
    }
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        break;
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        break;
    case MODE_SAVE_TEXT: {
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectSaveText(name, item);
        break;
    }
    case MODE_LOAD_TEXT: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<T> item(value);
        TransferObjectLoadText(name, item);
        return;
    }
    default:
        __assume(0);
    }
}

template void CPersistContext::Transfer<CIntelligentPointer<CThing> >(const char* name, CIntelligentPointer<CThing>& value, const CIntelligentPointer<CThing>& defaultValue);