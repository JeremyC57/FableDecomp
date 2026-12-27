// CConsoleCommandParameters::GetCorrectlyTypedParameter(long) -- an empty generic variable that has the type of parameter <index>
// Leaf: ?GetCorrectlyTypedParameter@CConsoleCommandParameters@@QBE?AVCGenericVar@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EA6C0, 124 bytes. Caller: 0x009EBDD0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CCharString's constructors 0x0099E4B0 and 0x0099EC30 and its destructor 0x0099EAE0; class table 0x0129C3E4.
// Unit: CGenericVar's default constructor 0x009EA150 stands in this file; its row includes it. This function expands it, as Fable.exe does.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CGENERICVAR_DEFAULT_CTOR
#include "engine/CConsoleCommandBase.h"

// 0x009EA150
CGenericVar::CGenericVar()
{
    Type = GENERIC_VAR_NULL;
}

// 0x009EA6C0
CGenericVar CConsoleCommandParameters::GetCorrectlyTypedParameter(long index) const
{
    CGenericVar var;
    var.InitAsType(ParamTypes[index]);
    return var;
}
