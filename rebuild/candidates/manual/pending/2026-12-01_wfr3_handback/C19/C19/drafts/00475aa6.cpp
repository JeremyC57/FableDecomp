// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<CCharString, EGameAction>& out) -- clear the map, read the count, then read each string key and game-action value and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@W4EGameAction@@VCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@W4EGameAction@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00475AA6, length 237 bytes (__fastcall stream, out).
// Identity: the catalog label <pair<long,long>, CCharString> is propagated; the map here is <CCharString, EGameAction> (Ego_r.pdb 0x00474D68 /
//   FableWin.pdb 0x01A034A0 ??$GFSerialiseMapBinaryIn@W4EGameAction@@VCCharString@@...).
// Callees: map::clear 0x00453630, map::insert 0x004758E3, EGameAction traits 0x00475B93 (out of line), the CCharString traits reader
//   (stream slot 6 ReadNullTerminatedString 0x00995D30), CCharString ctor / dtor / operator=.
// wfr3 C19 (u4): the local CCharString / reader / map / CPersistTraits models are replaced by the shared GFSerialiseMapBinaryIn body of
//   engine/CPersistTraits.h (the landed 0x00632B90 recipe: retail stream models, fable_string.h, stlport/fable_map.h with
//   STLP_TREE_CLEAR_OUTOFLINE, the visible generic traits body and the CCharString reader); the value traits call binds 0x00475B93
//   ?TransferBinaryIn@?$CPersistTraits@W4EGameAction@@@@QAEXAAVCMemoryDataInputStream@@AAW4EGameAction@@@Z.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/EGameAction.h"
#include "engine/CPersistTraits.h"

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<EGameAction, CCharString, std::less<CCharString> >(CMemoryDataInputStream& is, std::map<CCharString, EGameAction, std::less<CCharString>, std::allocator<std::pair<const CCharString, EGameAction> > >& m);
