// public: __thiscall std::multimap<class CCharString, long, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, long>>>::multimap<class CCharString, long,
// Leaf: ??0?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045433F; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00455EAC (CSoundThemeDef::CSoundThemeDef) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?map@map_T_0045433f@std@@QAEPAU12@XZ.
// Model: the caller 0x00455EAC's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at a6a7b45aa9).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CRGBColour.h"
class CPersistContext;
class CSoundThemeDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSoundThemeDef();                                    
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    CRGBColour EditColour;
    long AtmosIndex;
    long MusicSet;
    float Gain;
    float Range;
    float Granularity;
    std::multimap<CCharString, long> AtmosGroupMap;
    bool PlayOnlyWhenInside;
    bool PlayQuietlyWhenInside;
    bool PlayOnlyWhenOutside;
    bool PlayQuietlyWhenOutside;
};

#pragma optimize("s", on)
template  std::multimap<CCharString, long, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > >::multimap<CCharString, long, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > >();
