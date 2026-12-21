// public: __thiscall std::map<enum EOpinionDeedType, bool, struct std::less<enum EOpinionDeedType>, class std::allocator<struct std::pair<enum EOpinionDeedType const, bool>>>::map<enum EOpinionDeedType,
// Leaf: ??0?$map@W4EOpinionDeedType@@_NU?$less@W4EOpinionDeedType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00453465; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00456D25 (COpinionDeedMaskDef::COpinionDeedMaskDef) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?map@map_T_00453465@std@@QAEPAU12@XZ.
// Model: the caller 0x00456D25's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EOpinionDeedType.h"
class CPersistContext;
class COpinionDeedMaskDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    COpinionDeedMaskDef();                                    
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::map<EOpinionDeedType, bool> DeedEnabled;
};
template  std::map<EOpinionDeedType, bool, std::less<EOpinionDeedType>, std::allocator<std::pair<EOpinionDeedType const, bool> > >::map<EOpinionDeedType, bool, std::less<EOpinionDeedType>, std::allocator<std::pair<EOpinionDeedType const, bool> > >();
