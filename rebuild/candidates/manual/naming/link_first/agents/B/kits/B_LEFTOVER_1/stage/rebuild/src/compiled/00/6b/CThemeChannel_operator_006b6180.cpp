// CThemeChannel::operator=(const CThemeChannel&) -- memberwise assignment (compiler-generated in the PDBs, written out in engine/CIDrawEnvironment.h) of an environment theme channel: 19 colours, 30 scalers, then the 3 texture sets (two CArray assignments each)
// Leaf: ??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B6180, 208 bytes incl. padding (ret 4).
// Callees: CArray<long>::operator= @ 0x00454886, CArray<float>::operator= @ 0x0045EF2D (incremental-link thunks;
//          manifest "CActiveFile::operator=" is propagated).
// Name: the PDB constructor and destructor stand in CIDrawEnvironmentParams (??0CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ).
// The manifest label "CBlendedEnvironmentTheme::operator=" is propagated: this is the sibling CThemeChannel (no TimeOfDay).
// Layout (Ego_r.pdb CThemeChannel with the retail 12-byte CArray, so 0x1F0 not 0x208):
//          +0 Colours CRGBFloatColour[19], +0x130 Scalers float[30], +0x1A8 TextureSets CIDrawEnvironmentTextureSet[3]
//          (+0 Textures CArray<long>, +0xC Blends CArray<float>).
// NF48 (round 7): CArray<T> is the shared engine/CArray.h (a public STLport 4.6.2 std::vector<T>, was a local CArray template with
// its own operator=); FABLE_RETAIL_STLP_VECTOR_ASSIGN declares vector<long>::operator= (0x00454886) and vector<float>::operator=
// (0x0045EF2D) out of line, which CArray's implicit operator= calls.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN
#include "engine/CIDrawEnvironment.h"
namespace {
void EmitThemeChannelAssign(CIDrawEnvironmentParams::CThemeChannel& a, const CIDrawEnvironmentParams::CThemeChannel& channel)   // Fidelity: scaffolding, not retail
{
    a = channel;
}
void (*const s_emit)(CIDrawEnvironmentParams::CThemeChannel&, const CIDrawEnvironmentParams::CThemeChannel&) = EmitThemeChannelAssign;
}
