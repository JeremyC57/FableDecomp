// SSampleHeader::`scalar deleting destructor'
// Leaf: ??_GSSampleHeader@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EF90, 30 bytes; calls the destructor 0x00C3B840. Nothing refers to it.
// Identity: descriptive; this part of libpk has no PDB and no RTTI.
// Naming (kit C_BANKREC_1): the self was ?ScalarDeletingDestructor_00c2ef90@T@@QAEPAXI@Z.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CBankProcessor.h"
namespace {   // Fidelity: scaffolding, not retail
void DeleteOne(SSampleHeader* record) { delete record; }
}
