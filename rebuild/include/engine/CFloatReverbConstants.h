#ifndef FABLE_PASS22_CFLOATREVERBCONSTANTS_H
#define FABLE_PASS22_CFLOATREVERBCONSTANTS_H
#ifdef FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
// Original GameCODA2.10 debug CodeView: complete data layout and used original API.
#include "engine/CFloatShortReverbConstants.h"
#include "engine/CReverbConstants.h"
class CFloatReverbConstants : public CReverbConstants {
public:
 CFloatShortReverbConstants m_ShortRvbConstants[4]; // +0x1c
#ifdef FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
 // Retail opt-in: the constructor 0x00C69840; the destructor 0x00C69870 is compiler-generated (SDK 2.10 type record).
 CFloatReverbConstants() {}
#else
 virtual ~CFloatReverbConstants();
#endif
};
#if defined(_MSC_VER) && defined(_M_IX86)
typedef char CFloatReverbConstantsSizePass22[(sizeof(CFloatReverbConstants)==44)?1:-1];
#endif
#endif // FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#endif
