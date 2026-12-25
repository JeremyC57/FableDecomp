// SSampleHeader's scalar deleting destructor -- the compiler writes it for `delete`
// Leaf: ??_GSSampleHeader@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2EF90, 30 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): it calls the destructor of the record, 0x00C3B840, and frees the block. Nothing in Fable.exe refers to it.
// Callees: ~SSampleHeader 0x00C3B840, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"
void DeleteSSampleHeader(SSampleHeader* record)   // emission helper, not a retail function
{
    delete record;
}
