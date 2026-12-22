// CBaseList::CBaseList(TCHAR* pName) -- DirectShow BaseClasses wxlist.cpp: an empty list with the default node cache of 10
// Leaf: ??0CBaseList@@QAE@PAG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CB12E0, `ret 4`.
// Identity: vendor proof: strmbase (DX9 SDK Summer 2004) wxlist.obj ??0CBaseList@@QAE@PAG@Z, 28 bytes verified; the name is unused in the release build.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxlist.cpp) ??0CBaseList@@QAE@PAG@Z -- 28 bytes verified against Fable.exe 0x00CB12E0
#include "engine/CBaseList.h"

CBaseList::CBaseList(unsigned short*)
    : m_pFirst(0), m_pLast(0), m_Count(0), m_Cache(10)   // DEFAULTCACHE
{
}
