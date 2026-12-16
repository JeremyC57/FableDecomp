// StaticInitialization::Initialize_CUnprovenGlobal_013CB498() -- construct the original static object and register its destructor.
// Leaf: _$E1
// Identity: proven original CScratchBuffer from own vtable/base chain and constructor, global013CB498 ->original destructor callback. Compiler-generated initializer performs base construction, genuine derived vtable store and atexit registration. Global spelling GScratchBuffer (two PDBs; see Naming below).
// Layout: true original polymorphic hierarchy and typed named fields, PCsize20. No opaque base/vptr. Original base constructors/destructors external; derived implicit destructor is genuine. CInkeyBuffer CCharEvent4 donor wchar_t Char/boolPressed has no provable class key/qualified scope; explicit CUnprovenCharEvent projection preserves only verified fields/size without claiming original V/U identity. For shader layout, typed range12 and genuine STLport CArray/vector12 reconcile donor336->retail332; CCharString non-POD by-value PeekName ABI retained. Available shader header aliased. No handwritten initializer/callback wrapper.
#include <stddef.h>
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CInitBaseClass:public CBaseClass{public:bool Valid;CInitBaseClass();virtual ~CInitBaseClass();virtual void Validate()const;};
class CScratchBuffer:public CInitBaseClass{public:unsigned char* Buffer;bool Locked;long NoBytes;CScratchBuffer(){}};CScratchBuffer GScratchBuffer;
#ifdef _MSC_VER
typedef char OwnerSize[sizeof(CScratchBuffer)==20?1:-1];
#endif
// Naming (P4B_EP9, 2026-12-16): datum 0x013CB498 ?CUnprovenGlobal_013CB498@@3VCScratchBuffer@@A -> ?GScratchBuffer@@3VCScratchBuffer@@A: Ego_r
//   (.\Release\lib_global_data.obj procs 4 / 6) and FableWin (.\Debug\lib_global_data.obj procs 5 / 10) both name this initializer
//   `dynamic initializer for 'GScratchBuffer'` and its atexit destructor, and Ego_d carves the PUB32 ?GScratchBuffer@@3VCScratchBuffer@@A
//   (the GInkeyBuffer pattern of the same object, NF495). Every binder of 0x013CB498 now spells GScratchBuffer (was g_ScratchBuffer).
