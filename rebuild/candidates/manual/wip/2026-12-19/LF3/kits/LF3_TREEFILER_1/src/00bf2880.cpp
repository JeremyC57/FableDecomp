// CEngineTreeFilerBase::CEngineTreeFilerBase() -- an empty tree filer: BaseNode (+0) = 0 (KeySize is set later by the owner)
// Leaf: ??0CEngineTreeFilerBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF2880, 9 bytes: mov eax,ecx ; mov dword ptr [eax],0 ; ret.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ??0CEngineTreeFilerBase@@QAE@XZ (public), MAP P1; the landed caller 0x00BCA0D0 binds this
//   spelling here. Layout Ego_r.pdb CEngineTreeFilerBase (8 bytes): BaseNode CNodeHeader* +0, KeySize long +4. The class is the shared
//   engine/CEngineTreeFiler.h model (FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR declares the public ctor).
//   Was the shared stand-in ?Init@T@@QAEPAU1@XZ (10 rows, a strong duplicate).
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR
#include "engine/CEngineTreeFiler.h"

CEngineTreeFilerBase::CEngineTreeFilerBase()
    : BaseNode(0)
{
}
