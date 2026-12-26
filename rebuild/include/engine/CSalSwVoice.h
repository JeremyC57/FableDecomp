#ifndef FABLE_CSALSWVOICE_H
#define FABLE_CSALSWVOICE_H
#include "engine/CSalSwBaseVoice.h"
// Original SDK base chain; no added instance storage in CSalSwVoice.
#ifdef FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
// Retail opt-in (NFB26 run u1, rows 0x00C55130 ~CSalSw3DVoice / 0x00C3F620): CSalSwVoice declares no destructor. Retail's
// ??1CSalSwVoice 0x00C3F620 is `jmp ??1CSalSwBaseVoice` (0x00C3F490), the implicit member VC7.1 emits where it is needed out of line
// (the unwind funclets 0x01215220 / 0x01216160 / 0x012161F0 jump to it), and ~CSalSw3DVoice 0x00C5517F calls ~CSalSwBaseVoice
// directly. SDK 2.10 SalPlatform.obj / SalSw3DVoice.obj have no ??1CSalSwVoice call in the derived destructors either.
#ifdef FABLE_RETAIL_CSALSWVOICE_INLINE_CTOR
// Opt-in: the GameCODA library flags it as compiler-generated, no PDB of the game has the class; the constructor is written out.
class CSalSwVoice:public CSalSwBaseVoice {public: CSalSwVoice() { }};        // 0x00C3F600
#else
class CSalSwVoice:public CSalSwBaseVoice {};
#endif
#else
class CSalSwVoice:public CSalSwBaseVoice {public: virtual ~CSalSwVoice();};
#endif
#endif
