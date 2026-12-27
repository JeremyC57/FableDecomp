// PKSerialiseCParser::TransferShort(unsigned short* value) -- reads or writes the 2 bytes of the value
// Leaf: ?TransferShort@PKSerialiseCParser@@QAE_NPAG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C31B70, 15 bytes.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The class is that of its callee Transfer 0x00C31B30 (its trace strings name PKSerialiseCParser.cpp); the
//   method is named after what the callers 0x00C3B850 and 0x00C3B970 pass, as TransferSize 0x00C31B50 is.
// Naming (kit C_BANKREC_1): the self was ?ForwardWithConstant_00c31b70@CMainGameComponent@@QAEXPAX@Z.
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#include "engine/PKSerialiseCParser.h"

bool PKSerialiseCParser::TransferShort(unsigned short* value)
{
    return Transfer(value, 2);
}
