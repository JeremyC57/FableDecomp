// `dynamic atexit destructor for 'CShaderRenderManager::SingletonInstance'' -- destroys the static CShaderRenderManager::SingletonInstance at exit (??1CShaderRenderManager@@UAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A4C0, 10 bytes: b9 70 c4 3b 01 e9 26 07 76 ff (the `_$E2` the initializer row 0x01223D00 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_shader_render_manager.obj proc 138 / FableWin.pdb .\Debug\lib_shader_render_manager.obj proc 516: `dynamic atexit destructor for 'CShaderRenderManager::SingletonInstance'' (two PDBs; the objects agree).
//   The static: ?SingletonInstance@CShaderRenderManager@@0V1@A (0x013BC470), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP5; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223D00's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a4c0@@YIXXZ, ??1CShaderRenderManager@@UAE@XZ, ?SingletonInstance@CShaderRenderManager@@0V1@A).
#include "../src/compiled/01/22/CShaderRenderManager_dynamicinitializerforSingletonInstance_01223d00.cpp"
