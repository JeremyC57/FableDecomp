"""fixes.py ROOT : single rows of TABDTOR_1 whose prepared text is not right yet: 004db399 (base class with all its virtuals), 007a71b0 (pointer classes: destructor in place of the unnamed slot)"""
import sys,subprocess
root=sys.argv[1]
def ed(a,R):
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(root+'/'+f,encoding='utf-8',newline='').read().replace('\r\n','\n')
    for o,n in R: assert t.count(o)==1,(a,t.count(o),o); t=t.replace(o,n)
    open(root+'/'+f,'w',encoding='utf-8',newline='').write(t)
ed('004db399',(('#define FABLE_ONHIT_TEST_ACCESS\n#define FABLE_RETAIL_CTCDRIVERBASE_VIRTUALS\n','#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL   // CTCDriverBase with all its virtuals and its destructor\n'),))
ed('007a71b0',(('struct CBaseIntelligentPointer {\n    virtual void v00();\n','struct CBaseIntelligentPointer {\n    virtual ~CBaseIntelligentPointer();             // 0x00A01C10\n'),('   // vtable 0x01238C6C\n    virtual void v00();\n','   // vtable 0x01238C6C\n')))
print('2 rows')
# used copies of a pointer template's deleting destructor in the form of its home (owner rule 2026-12-23 21:41)
for a in ('008e8c50','00957210','009572a0'):   # home 0x004D6915 is compiled for size: the shared header's own switch
    ed(a,(('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // its deleting destructor in the size form of 0x004D6915\n'),))
ed('004de700',(('class CCharString; enum ETCInterfaceType;\n#pragma optimize("s", on)\nclass CThing;\n','class CCharString; enum ETCInterfaceType;\nclass CThing;\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n// Fidelity: scaffolding, not retail: declared before the size pragma, so the deleting destructor of this pointer class gets the speed form of its home 0x0048A4F0.\ntemplate <> inline CIntelligentPointer<const CThing>::~CIntelligentPointer() { }\ntemplate <> inline CIntelligentPointer<const CThing>::CIntelligentPointer() { }\nFABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<const CThing>) == 8);\n#pragma optimize("s", on)\n'),
 ('\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\nclass CTCCreatureItemLevitationBase','\nclass CTCCreatureItemLevitationBase')))
print('4 pointer copies')
