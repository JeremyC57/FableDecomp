// CResource::CResource() -- default constructor: reference count 1 (counted-pointee base), own vtable, not in a list, unlinked, size and last-used frame 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FBEC0, length 33 bytes (+15 int3 padding).
// Leaf: ??0CResource@@QAE@XZ
// Retail bytes:  mov eax,ecx ; xor ecx,ecx ; mov dword ptr [eax+4],1 ; mov dword ptr [eax],offset CResource::`vftable' ;
//                mov [eax+8],ecx ; mov [eax+0Ch],ecx ; mov [eax+10h],ecx ; mov [eax+14h],ecx ; mov [eax+18h],ecx ; ret
// Vtables (rtti-vtables.tsv): 0x012354A4 = CResource; its base CIVCountedPointeeBase (0x012354D0) is constructed inline
// and its own vtable store is dead (dropped). Members are the PDB ones (engine/CResource.h; the unnamed +4 word is the
// counted-pointee reference count).
// Shape: the base's count store precedes the derived vtable store; the five derived initialisers share one zero register.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#include "engine/CResource.h"

#pragma optimize("s", on)
namespace {
// The class table of CResource and its deleting destructor 0x004664FF come from a unit that is built for size.
void* CopyResource(const CResource& resource)   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
{
    return new CResource(resource);
}
}
#pragma optimize("", on)

CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
}