// Size mode: 0x004EA2BB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
// Leaf: ??1?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ
// Naming (PLAN5 P4A_MIX16): FableWin.pdb ??1?$CPersistTraits@VCReplaceableMeshes@NGraphicAppearance@@@@QAE@XZ, the traits object's destructor
//   (its caller 0x004EA21E binds this spelling). DefaultVal (Ego_r.pdb CReplaceableMeshes: CArray<CEngineGraphic> Vector at +0) frees its
//   buffer; was the free __fastcall stand-in OnReadFinished(S*) (same bytes: the object in ecx).
namespace NGraphicAppearance {
class CReplaceableMeshes {
public:
    void* VectorData;                       // +0 the array's buffer (modelled by its first word)
};
}
template <class T> class CPersistTraits;                 // engine/CPersistTraits.h's primary template (named only)
template <> class CPersistTraits<NGraphicAppearance::CReplaceableMeshes> {
public:
    NGraphicAppearance::CReplaceableMeshes DefaultVal;
    ~CPersistTraits();
};
CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::~CPersistTraits()
{
    if (DefaultVal.VectorData)             // DefaultVal's inlined destructor
        free(DefaultVal.VectorData);
}
