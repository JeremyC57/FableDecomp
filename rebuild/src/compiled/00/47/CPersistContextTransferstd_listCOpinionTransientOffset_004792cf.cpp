// CPersistContext::Transfer<std::list<COpinionTransientOffset> >(std::list<COpinionTransientOffset>& value) -- the one-argument persist transfer: CheckCRC(""), then the list traits read or write the value by mode
// Leaf: ??$Transfer@V?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@CPersistContext@@QAEXAAV?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004792CF, 79 bytes, compiled for size.
// Identity: called by COpinionDeedEffectsDef::Transfer 0x00478EE2 for Effects at +0x4C, which already binds this name; the traits functions are
//   0x00479369 and 0x0047931E. Ego_r.pdb and FableWin.pdb have the form with a name argument; TLC's persist macro drops it.
#pragma optimize("y", off)
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template<> void CPersistContext::Transfer<std::list<COpinionTransientOffset> >(std::list<COpinionTransientOffset>& value)
{
    CheckCRC("");
    CPersistTraits<std::list<COpinionTransientOffset> > traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream, value);
        return;                                          // Shape: with break each arm forms the traits' address again (+3 bytes)
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream, value);
        return;
    }
}
