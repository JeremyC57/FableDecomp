// CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType) -- a parameter list holding one type
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EBB30, 70 bytes (80 with padding). PDB: ??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@@Z.
//   Catalog label "Vector_PushElementOrReallocate" is wrong.
// Callee: the shared STLport vector<4-byte scalar>::_M_insert_overflow(pos, x, tag, 1, true) 0x009EF900 (also called by
//   the landed push_back 0x009EBD90).
// Shape: the shared STLport vector, then the inline AddParameterType -> push_back per type (placement null test, else the growth insert).
//   The tag is __false_type: STLport 4.6 does not know an enum to be POD. Retail homes the 1-byte tag on the first argument slot even while
//   that slot is still the live x, which VC7.1 does only when it sees that the callee never reads the tag: the insert is noinline, not declared.
// Layout: retail CConsoleCommandParameters = STLport vector<EGenericVarType> ParamTypes (12 bytes; PDB 16).
// Leaf: ??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@@Z
// One unit: the four constructors and AddParameterType 0x009EBD90 stand together in lib_console2.obj of the PDB builds, in this order as in retail; the
//   constructors expand AddParameterType, so one source holds the five (0x009EBB80, 0x009EBC00, 0x009EBCB0 and 0x009EBD90 include this file).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth insert stays a call but its body is seen: the tag is homed on the live argument slot
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE
#include "engine/CConsoleCommandBase.h"


CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type)
{
    AddParameterType(type);
}

CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type1, EGenericVarType type2)
{
    AddParameterType(type1);
    AddParameterType(type2);
}

CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type1, EGenericVarType type2, EGenericVarType type3)
{
    AddParameterType(type1);
    AddParameterType(type2);
    AddParameterType(type3);
}

CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type1, EGenericVarType type2, EGenericVarType type3,
                                                     EGenericVarType type4)
{
    AddParameterType(type1);
    AddParameterType(type2);
    AddParameterType(type3);
    AddParameterType(type4);
}

void CConsoleCommandParameters::AddParameterType(const EGenericVarType& type)
{
    ParamTypes.push_back(type);
}
