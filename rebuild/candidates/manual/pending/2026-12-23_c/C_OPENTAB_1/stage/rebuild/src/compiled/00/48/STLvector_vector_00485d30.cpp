// std::vector<CEnginePrimitiveHandle>::vector(size_type) -- STLport 4.6 _vector.h: room for n handles, then n copies of an empty handle
// Leaf: ??0?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485D30, 135 bytes, `ret 4`, compiled for size with a frame pointer. Six calls, all from constructors: 0x0047DFC8, 0x0049170A,
// 0x00491717, 0x005C39AA, 0x00657D82 and 0x0082A475.
// Callees: _Vector_base(size_type, const allocator&) 0x00485779, CBaseClass::CBaseClass 0x0099A2D0, __uninitialized_fill_n 0x0043F6C0, ~CBaseClass 0x0099A2E0.
// Name: FableWin.pdb and Ego_d.pdb.
// The empty handle is built and destroyed in place (class table 0x0122F598). __uninitialized_fill_n is only declared here: its home is speed code.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FORCEINLINE_RELEASE
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29   // the handle's constructor is expanded in place
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)

template std::vector<CEnginePrimitiveHandle>::vector(unsigned int);
