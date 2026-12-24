// CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType, EGenericVarType, EGenericVarType, EGenericVarType) -- a parameter list holding four types
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EBCB0, 221 bytes (224 with padding). PDB: ??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@000@Z.
//   Catalog label "Vector_InitAndAppendFour" is wrong.
// Callee: the shared STLport vector<4-byte scalar>::_M_insert_overflow(pos, x, tag, 1, true) 0x009EF900 (also called by
//   the landed push_back 0x009EBD90).
// Shape: the shared STLport vector, then the inline AddParameterType -> push_back per type (placement null test, else the growth insert).
//   The tag is __false_type: STLport 4.6 does not know an enum to be POD. Retail homes the 1-byte tag on the first argument slot even while
//   that slot is still the live x, which VC7.1 does only when it sees that the callee never reads the tag: the insert is noinline, not declared.
// Layout: retail CConsoleCommandParameters = STLport vector<EGenericVarType> ParamTypes (12 bytes; PDB 16).
// Leaf: ??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@000@Z
// Option S: one unit with 0x009EBB30, whose file defines the four constructors and AddParameterType.
#include "../src/compiled/00/9e/CConsoleCommandParameters_CConsoleCommandParameters_009ebb30.cpp"
