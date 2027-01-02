// CShaderBankEntry::~CShaderBankEntry() -- implicit destructor of a shader bank entry: VSConstantLayout, the ShaderConstants strings and block, the ShaderCode block, then ~CBaseClassNonCopyable
// Leaf: ??1CShaderBankEntry@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x00A62120: the unit of the constructor of CShaderBankEntry. FableWin.pdb has both in lib_shader_data_bank.obj: the constructor with its lines (lib_shader_data_bank.cpp 524 to 546), the destructor without any.
//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/a6/CShaderBankEntry_CShaderBankEntry_00a62120.cpp"
