"""src.py : texts of C_CLEAN_3"""
import os
LEAF={'004cbbb0':'??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABU01@@Z'}
UNW='01212ee0 01212eeb 01212ef3 01213050 01213690 01216318'.split()
PAR={}; FLAGS={}; SAME=[]; HED=[]
T='''// std::pair<CIntelligentPointer<CThing>, CTCBase*>::pair(const pair&) -- STLport stl/_pair.h: the pointer is copied (base constructor, own vtable, item of the source), then the component
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CBBB0, 47 bytes, thiscall, returns this, `ret 4`; no caller and no stored address in Fable.exe.
// Name: the types are those of FableWin.pdb: thing.obj has this pair only with CTCBase* (the element of CThing::TCsToBeRemoved). The constructor itself is spelled as in STLport, which no PDB has. It stands
//   among the functions of thing.obj, right behind the other constructor of the same pair, 0x004CBB80.
// Callees: CBaseIntelligentPointer: constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCBase;

typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TComponentToRemove;
template TComponentToRemove::pair(const TComponentToRemove&);
'''%LEAF['004cbbb0']
def texts(src): return {'004cbbb0':T}
