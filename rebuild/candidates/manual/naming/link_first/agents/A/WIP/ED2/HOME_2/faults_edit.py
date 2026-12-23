"""faults_edit.py : the three rows with a faulty used copy (main, 2026-12-23): 0x00550010 / 0x00550020 read the font manager at +0x7C (opt-in for +0x84 missing); 0x00917BB0 models ~CCreatureActionBase at slot 12 (retail slot 0)"""
import glob
def ed(a,old,new,n=1):
    p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; b=open(p,'rb').read(); crlf=b'\r\n' in b; t=b.decode('latin-1').replace('\r\n','\n'); assert t.count(old)==n,(a,t.count(old)); t=t.replace(old,new); open(p,'wb').write((t.replace('\n','\r\n') if crlf else t).encode('latin-1')); print(p)
for a in ('00550010','00550020'): ed(a,'#define FABLE_RETAIL_CSYSTEMMANAGER\n','#define FABLE_RETAIL_CSYSTEMMANAGER\n#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER   // PFontManager at retail +0x84, as ~CText 0x0054F6E0 reads it\n')
ed('00917bb0','    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();\n','    virtual ~CCreatureActionBase();                     // slot 0, 0x00693EF0\n    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();\n')
ed('00917bb0','    unsigned char _body[0xa4];\n    virtual ~CCreatureActionBase();                     // 0x00693EF0\n','    unsigned char _body[0xa4];\n')
