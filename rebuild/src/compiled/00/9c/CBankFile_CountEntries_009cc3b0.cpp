// CBankFile::CountEntries() const -- how many of the Size entry slots hold a live entry
// Leaf: ?CountEntries@CBankFile@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC3B0. An unsigned count up to Size (+0x04) with EntryExists (0x009CC190) expanded in place:
//   the `index != 0` test is taken on the strength-reduced record offset, PackedValid (+0x68) is asked GetSize (+0x6C) and, when packed,
//   CPackedUIntArray::operator[] @ 0x00A629F0 on index - 1; otherwise RuntimeData[index].Valid (+0x20 begin, +9 in the 12-byte record).
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the CBankFile_Retail stand-in view replaced by the shared
//   engine/CBankFile.h, which now carries the retail layout (sizeof 0x110, PackedValid +0x68 asserted), with the switches of the landed
//   caller 0x009CEC60 that this body needs: FABLE_RETAIL_CBANKFILE_UPDATE_PASS27 (declares CountEntries), _FILENAMEINDICES (typed
//   RuntimeData) and _ADDENTRYMULTIPLEFILES (the inline EntryExists body of 0x009CC190). Defined on the real class in the Ego_r.pdb /
//   FableWin.pdb spelling ?CountEntries@CBankFile@@QBEKXZ, which the table already binds to this address (witness 0x009CEC60). Was
//   ?CountEntries@CBankFile_Retail@@QBEKXZ.
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

unsigned long CBankFile::CountEntries() const
{
    unsigned long count = 0;
    for (unsigned long index = 0; index < Size; ++index) {
        if (EntryExists(index))
            ++count;
    }
    return count;
}
