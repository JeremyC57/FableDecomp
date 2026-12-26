import os
def ed(f,*r):
    t=open(f,encoding='latin-1',newline='').read()
    for a,b in r: assert t.count(a)==1,(f,t.count(a),a[:60]); t=t.replace(a,b)
    os.remove(f); open(f,'w',encoding='latin-1',newline='').write(t)
ed('CBankProcessor.h',('#ifdef FABLE_RETAIL_BANK_CLASS\n#define FABLE_RETAIL_BANK_LOAD_LOG\n#else\n#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23\n#endif\n','#define FABLE_RETAIL_BANK_LOAD_LOG\n'),
 ('#ifdef FABLE_RETAIL_BANK_CLASS\n#include "libpk/CStreamSoundBank.h"\ntypedef CStreamSoundBank CScriptHost;\n#else\n#include "libpk/CScriptHost.h"\n#endif\n','#include "libpk/CStreamSoundBank.h"\n'),
 ('CScriptHost*m_pManager','CStreamSoundBank*m_pManager'))
ed('CLoadLog.h',(' libpk/CScriptHost.h has the class with the list as its base; a file includes one of the two.',''))
ed('CStreamSoundBank.h',(" From libpk/CScriptHost.h, which\n// this header replaces (kit C_BANK_CLASS_1, 2026-12-23). Descriptive names (no PDB or RTTI for libpk).","\n// Descriptive names (no PDB or RTTI for libpk)."),
 ('it was CScriptHost, CUnprovenPKObject_00c099f0, CVtable_012b25a8 and\n// others here. The','the\n//'))
os.remove('CScriptHost.h')
