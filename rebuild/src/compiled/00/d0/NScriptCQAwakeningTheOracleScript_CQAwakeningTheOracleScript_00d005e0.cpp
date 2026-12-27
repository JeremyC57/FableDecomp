// NScript::CQ_AwakeningTheOracleScript::~CQ_AwakeningTheOracleScript() -- the quest script's compiler-generated destructor: clear and free the cs_chars and cs_args maps, destroy the DiggingPoints CScriptThings (virtual dtor) and free the vector, then ~CScriptBase
// Leaf: ??1CQ_AwakeningTheOracleScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D005E0, 185 bytes. Sole caller: the ??_G 0x00D005C0, slot 0 of the script vtable
//   0x012C78B0 (no RTTI COL: the NScript TUs; slots 1..4 = RegisterMain 0x00CFAEB0, Main 0x00CFB080, Init 0x00CFADD0,
//   OnPersist 0x00CFAF70, the CQ_AwakeningTheOracleScript members per Ego_r.pdb), stored by the class's ctor 0x00CFAD30.
// Identity: the ??_G/??1 pair closes the Q_AwakeningTheOracle TU (0x00CFAD30 ctor .. 0x00D00440 CLostBayCutsceneTrigger::Main,
//   then this pair, then 0x00D006A0 CQ_BanditCampScript); Ego_r.pdb ??1CQ_AwakeningTheOracleScript@NScript@@UAE@XZ (0x00D02380).
//   No vtable store: the dtor is compiler-generated (the class declares none), and so is CLevelScriptBase<T>'s (retail's
//   out-of-line copies 0x00CDD100..0x00CDD150 are bare `jmp ~CScriptBase`), so the tail jump goes to ~CScriptBase 0x00CBD510.
// Callees: STLport _Rb_tree<..>::_M_erase for map<CCharString, CScriptGameResourceObjectScriptedThingBase> 0x00CD344A and
//   map<CCharString, CCharString> 0x009AA830 (bound PDB-format spellings); free 0x00BFEA14; CScriptThing's virtual dtor (slot 0,
//   `push 0 ; call [eax]`); CScriptBase::~CScriptBase 0x00CBD510.
// Layout (Ego_r.pdb less 0x14 for the retail script base, 12-byte STLport containers): bools/longs +0x48..+0x70,
//   DiggingPoints vector<CScriptThing> +0x74, cs_args map<CCharString,CCharString> +0x80 (node 0x18 in the ctor),
//   cs_chars map<CCharString,CScriptGameResourceObjectScriptedThingBase> +0x8C (node 0x24).
// TU: the compiler writes this function in the file of 0x00CFAD30, which is included with no code of its own.
#include "../src/compiled/00/cf/NScriptCQAwakeningTheOracleScript_CQAwakeningTheOracleScript_00cfad30.cpp"
