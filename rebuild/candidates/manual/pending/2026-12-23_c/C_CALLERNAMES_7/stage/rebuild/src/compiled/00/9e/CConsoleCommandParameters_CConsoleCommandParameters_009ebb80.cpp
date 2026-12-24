// CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType, EGenericVarType) -- a console command's parameter list holding two types
// Leaf: ??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EBB80, 125 bytes (+ int3 padding), thiscall `ret 8h`, returns this.
// Identity: Ego_r.pdb name set `??0CConsoleCommandParameters@@QAE@W4EGenericVarType@@0@Z`; callers in CConsole::Initialise 0x009ED20C / 0x009ED363 (the console command
//   registrations: `push type ; push type ; lea ecx,[esp+..] ; call`). Siblings landed: the one-type ctor 0x009EBB30 and
//   the four-type ctor 0x009EBCB0 (this source is that one with two parameters). The catalog label "vector_construct_pair" is wrong.
// Callee: the shared STLport vector<4-byte scalar>::_M_insert_overflow(pos, x, tag, 1, true) 0x009EF900.
// Shape: the shared STLport vector, then the inline AddParameterType -> push_back per type (placement null test, else the growth insert).
//   The tag is __false_type: STLport 4.6 does not know an enum to be POD. Retail homes the 1-byte tag on the first argument slot even while
//   that slot is still the live x, which VC7.1 does only when it sees that the callee never reads the tag: the insert is noinline, not declared.
// Layout: retail CConsoleCommandParameters = STLport vector<EGenericVarType> ParamTypes (12 bytes; PDB 16).
// Option S: one unit with 0x009EBB30, whose file defines the four constructors and AddParameterType.
#include "../src/compiled/00/9e/CConsoleCommandParameters_CConsoleCommandParameters_009ebb30.cpp"
