#ifndef FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERC3DVECTORSIZE_H
#define FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERC3DVECTORSIZE_H
// CPersistContext::Transfer<C3DVector>(const char*, C3DVector&, const C3DVector&) 0x004859AD, 153 bytes
// (??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@ABV1@@Z, Ego_r.pdb / FableWin.pdb): the instance Fable.exe keeps is
// size-optimised code with a frame pointer. A speed unit whose Transfer<T> body is visible (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY)
// would write a 248-byte speed copy of it. This is the text of the home row, as an explicit specialization in the mode of the home.
// Include it after the includes that a unit needs for CPersistContext.h and before the first Transfer of a C3DVector.
#if !defined(FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY)
#error "engine/CPersistContext_TransferC3DVectorSize.h needs FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY"
#endif
#include "engine/C3DVector.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> inline void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& defaultValue)
{
    CheckCRC(name);
    switch (Mode) {
    case MODE_LOAD_TEXT: {
        if (UseDefaults)
            value = defaultValue;
        CPersistContext_TransferableComponent<C3DVector> item(value);
        TransferObjectLoadText(name, item);
        break;
    }
    case MODE_SAVE_TEXT: {
        CPersistContext_TransferableComponent<C3DVector> item(value);
        TransferObjectSaveText(name, item);
        break;
    }
    case MODE_LOAD_BINARY: {
        CPersistTraits<C3DVector> traits;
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
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
