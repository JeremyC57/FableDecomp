import re,io,contextlib,os,sys
src_=open(os.environ['L']+'/t/fi.py').read().split('for a in Y:')[0]; exec(src_)
H=D+'fable_string.h'; h0=open(H).read(); C=D+'0099eb40.cpp'; c0=open(C).read()
A='CCharStringData(long length, char fill) : Data(length, fill), NoRefs(1) { }'; B=re.search(r'CBasicString\(unsigned long length, T fill\)\s*:[^{]*\{ SetString\(length, fill\); \}',h0)[0]; assert A in h0
V={'refs in body':[(A,'CCharStringData(long length, char fill) : Data(length, fill) { NoRefs = 1; }')],
'members in body':[(B,'CBasicString(unsigned long length, T fill) { PData = 0; StringLength = 0; DataLength = 0; UseFastExtend = true; SetString(length, fill); }')],
'both':[(A,'CCharStringData(long length, char fill) : Data(length, fill) { NoRefs = 1; }'),(B,'CBasicString(unsigned long length, T fill) { PData = 0; StringLength = 0; DataLength = 0; UseFastExtend = true; SetString(length, fill); }')]}
W_={'as is':c0,
'empty arm first':c0[:c0.index('    CCharStringData* data')]+'''    if (PStringData == 0) {
        PStringData = new CCharStringData(0L, ' ');
    } else if (PStringData->NoRefs > 1) {
        CCharStringData* copy = new CCharStringData(PStringData->Data.PeekData());
        UnassignString();
        PStringData = copy;
    }
}
''','call MakeOwnCopyOfData':c0[:c0.index('    CCharStringData* data')]+'''    if (PStringData != 0) {
        if (PStringData->NoRefs > 1) {
            CCharStringData* copy = new CCharStringData(PStringData->Data.PeekData());
            UnassignString();
            PStringData = copy;
        }
        return;
    }
    PStringData = new CCharStringData(0L, ' ');
}
'''}
for vn,v in [('plain',[])]+list(V.items()):
    h=h0
    for x,y in v: h=h.replace(x,y)
    open(H,'w').write(h)
    for wn,w in W_.items(): open(C,'w').write(w); print(vn,'|',wn,'|',go('0099eb40',''))
open(H,'w').write(h0); open(C,'w').write(c0)
print(' '.join('T%d:%s'%(n,go('0099eb40','/d2inlT%d'%n).split()[1]) for n in range(41,82,3)))
