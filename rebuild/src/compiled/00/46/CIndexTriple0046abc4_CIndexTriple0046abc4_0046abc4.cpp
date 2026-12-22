// CPersistTraits<CSoundBankEntry>::CPersistTraits() -- build DefaultVal: ID 0, the three CDefString members unset (-1)
// Leaf: ??0?$CPersistTraits@VCSoundBankEntry@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046ABC4, 18 bytes; size-optimised TU.
// Name: FableWin.pdb has exactly two constructors for this element, ??0?$CPersistTraits@VCSoundBankEntry@@@@QAE@XZ and ??0CSoundBankEntry@@QAE@XZ, and
//   retail has two equal 18-byte bodies, each called once, on the traits object of a serialiser: 0x0046AADE by GFSerialiseVectorBinaryOut<CSoundBankEntry>
//   0x0046AA91 and 0x0046ABC4 by GFSerialiseVectorBinaryIn<CSoundBankEntry> 0x0046AB33. Which body has which name is a placement (placement_guesses.tsv).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_CTORS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CPERSISTTRAITS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

inline CSoundBankEntry::CSoundBankEntry() : ID(0) {}
template CPersistTraits<CSoundBankEntry>::CPersistTraits();
