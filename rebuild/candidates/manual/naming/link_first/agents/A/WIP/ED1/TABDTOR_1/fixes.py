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
