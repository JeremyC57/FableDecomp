// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CMANAGEDTEXTUREOWNER
#ifndef FABLE_ENGINE_CMANAGEDTEXTUREOWNER_H
#define FABLE_ENGINE_CMANAGEDTEXTUREOWNER_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CResource.h"
class CManagedTextureOwner : public CResource {
public:
    virtual void ReleaseTexture() = 0;                                                                                       // slot 10 0x00BFEA08
    // the destructor is implicit (compiler-made in the PDBs)
#ifdef FABLE_RETAIL_CMANAGEDTEXTUREOWNER_CTOR_INLINE
    // Opt-in (account C, 2026-12-26, rows 0x00B2D9F0 / 0x00B2C400 / 0x009FFB50): ??0CManagedTextureOwner@@QAE@XZ (Ego_r.pdb, FableWin.pdb:
    // compiler-generated; written out here because the class has no Alloc factory). No layout change.
    CManagedTextureOwner() { }                                                                                               // 0x009FFB50
#endif
};
#endif
#endif
#ifndef FABLE_ENGINE_CMANAGEDTEXTUREOWNER_H
#define FABLE_ENGINE_CMANAGEDTEXTUREOWNER_H
// New header (chunk 767, row 0x009FD4D0). Retail RTTI .?AVCManagedTextureOwner@@ : CResource (+0) : CIVCountedPointeeBase
// (ghidra_out/rtti_bases.tsv); Ego_r.pdb sizeof 0x1C, no own data members (struct_layouts_egor.tsv). Its own virtuals are not
// declared yet. Needs FABLE_RETAIL_DEF_CLASS_BASE (the polymorphic retail CResource).
#include "rebuild_abi.h"
#include "engine/CResource.h"
class CManagedTextureOwner : public CResource {
#ifdef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
public:
    virtual void ReleaseTexture()=0;
#ifndef FABLE_RETAIL_PASS22_RESOURCE_ORIGINAL_SPECIAL_MEMBERS
    virtual ~CManagedTextureOwner();
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CManagedTextureOwner) == 0x1c);
#endif // FABLE_ENGINE_CMANAGEDTEXTUREOWNER_H
