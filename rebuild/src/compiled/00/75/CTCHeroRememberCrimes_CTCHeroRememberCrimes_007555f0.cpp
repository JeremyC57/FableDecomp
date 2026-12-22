// CTCHeroRememberCrimes::CTCHeroRememberCrimes(CThing* parent) -- CTCBase(parent), empty region -> (crime duration, fine) map, HasPaidTheFine = false
// Leaf: ??0CTCHeroRememberCrimes@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHeroRememberCrimes@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007555F0, 71 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, malloc @ 0x00BFEA0E (the STLport node allocator).
// Label: the manifest's "CEngineSubPrimitive2DClockSprite_Constructor" is a propagation -- the vtable stored, 0x0126980C,
// is CTCHeroRememberCrimes (its landed OnSerialise 0x007556B0 is slot 1 of that vtable).
// Layout (retail): RegionNamesToCrimeDurationAndFine = STLport map<CCharString, pair<long,long>> +0x0C (header +0x0C,
// node count +0x10, empty compare +0x14), HasPaidTheFine +0x18 (PDB +0x1C: Dinkumware map is 16 bytes).
// Shape: the STLport _Rb_tree constructor inlined: the alloc proxy nulls the header, allocate(1) mallocs one 0x1C-byte
// node (colour/parent/left/right + an 0xC-byte pair<const CCharString, pair<long,long>>), the count is zeroed, then
// _M_empty_initialize() writes colour red (0), root 0, leftmost/rightmost = header. Every header store re-reads the
// member (the node pointer stores may alias it); the zero register (ebx) is shared with the bool.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;

typedef std::map<CCharString, std::pair<long, long> > CCrimeMap;

class CTCHeroRememberCrimes : public CTCBase { public:          // vtable 0x0126980C
    CCrimeMap RegionNamesToCrimeDurationAndFine;        // +0x0C
    bool      HasPaidTheFine;                           // +0x18
    CTCHeroRememberCrimes(CThing& parent);
    virtual void OnInitialActivate();                       // 0x007555D0
    virtual bool HasFrameUpdate() const;                    // 0x00756BC0
    virtual void FrameUpdate();                             // 0x007555E0
    virtual ETCInterfaceType GetInterfaceType() const;      // 0x00756B90
    virtual CCharString GetClassTypeName() const;           // 0x00756BA0
    virtual bool IsComponentSerialisable() const;           // 0x00756BD0
protected:
    virtual void OnSerialise(CPersistContext& context, bool loading);   // 0x007556B0
};

CTCHeroRememberCrimes::CTCHeroRememberCrimes(CThing& parent)
    : CTCBase(parent)
    , HasPaidTheFine(false)
{
}