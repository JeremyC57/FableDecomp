// Leaf: ??0CPlayerGuiDef@@QAE@XZ
// CPlayerGuiDef::CPlayerGuiDef() -- construct the player-GUI definition: the CParentDefClassBase base, this vtable, then every non-POD member (35 STLport vectors zeroed inline, 7 CCharStrings and 3 maps constructed out of line)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00459BB6, length 622 bytes (no EH frame: the def TU has no unwinding).
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370; CCharString::CCharString() 0x0099E4B0 (x7);
// map<CCharString, long> ctor 0x00430345 (ScriptSprites, MiniMapGraphics); map<CCharString, EGameAction> ctor 0x00454AEF
// (GameActionValues). Vtable 0x012352DC.
// Layout: Ego_r.pdb CPlayerGuiDef (0xb50) with the retail sizes: the CParentDefClassBase base is 0x3c (PDB 0x40, as the
// landed CCardPositionsDef ctor 0x004F9D15 shows), and every STLport vector and map is 12 bytes (PDB 16), so retail
// is 0xab4 bytes; every computed offset agrees with the constructor's stores (StealthEyeGraphicFrames +0x150 ..
// RegionGraphFileName +0xa94).
// Shape: the members are constructed in declaration order from one zero register (edi); the vector default
// constructor stores _M_start, _M_finish, _M_end_of_storage through `lea eax,[esi+off]`.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUIDEF_CTOR_DECL
#define FABLE_RETAIL_CPLAYERGUIDEF_DTOR_DECL
#include "engine/CPlayerGuiDef.h"
#pragma optimize("s", on)
template <> std::map<CCharString, long>::map();          // 0x00430345
template <> std::map<CCharString, EGameAction>::map();   // 0x00454AEF

CPlayerGuiDef::CPlayerGuiDef()
{
}
