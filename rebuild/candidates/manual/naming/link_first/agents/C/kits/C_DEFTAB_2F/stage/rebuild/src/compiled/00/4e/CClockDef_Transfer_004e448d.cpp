// CClockDef::Transfer(CPersistContext&) -- move the members Sound and HandType through a persist context (slot 18 of the class table 0x01242C34)
// Leaf: ?Transfer@CClockDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E448D, 33 bytes.
// Name: Ego_r.pdb 0x0050630B, FableWin.pdb 0x01B9ED18.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CClockDef.h"
#pragma optimize("s", on)
class CPersistContext {
public:
    template <class V, class K> void TransferMap(std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& map);   // <long, CCharString> 0x00431493
    template <class T> void Transfer(T& value);              // <EClockHandType> 0x004E44AE
};

void CClockDef::Transfer(CPersistContext& context)
{
    context.TransferMap(Sound);
    context.Transfer(HandType);
}
