// CACompressor::CACompressor(void* workspace, long workspaceSize) -- base CBase(), own vtable, empty own-workspace vector, workspace pointer/size
// Leaf: ??0CACompressor@@QAE@PAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3AE70, length 45 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (stores the CBase vtable only). This class's vtable is
// 0x0129B424 (rtti-vtables.tsv: CACompressor).
// Layout from engine/CACompressor.h: Workspace +0x04, WorkspaceSize +0x08, CompressionOn +0x0c
// (left uninitialised), OwnWorkspace vector at +0x10. The vector has STLport's three pointers
// (+0x10/+0x14/+0x18); the PDBs' own vector is one dword larger. The vtable store precedes the
// vector's register-zeroed stores (an embedded member with an inline constructor), and the two
// arguments are assigned in the body (init-list members would sink the vtable store below them).
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CACOMPRESSOR_WORKSPACE_CTOR
#include "engine/CACompressor.h"

namespace {
// With one expanded use VC7.1 expands the destructor in the deleting destructor 0x009C6F40 of the class table too, as Fable.exe has it.
void KillOne(CACompressor* compressor) { compressor->CACompressor::~CACompressor(); }   // Fidelity: scaffolding, not retail; a use of the destructor, so that the compiler writes it
}

CACompressor::CACompressor(void* workspace, long workspace_size)
{
    Workspace = workspace;
    WorkspaceSize = workspace_size;
}
