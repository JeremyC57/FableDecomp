"""visit.py: libpk visitor locals: the base visitor class with the inline virtual destructor (its table is what the destructor stores)"""
import sys; sys.argv=sys.argv[:1]
from ccrow import *
import re,proof,difflib
import copies
T={'00c2bca0':('CParam_012b44b0','CVtable_012b44a8'),'00c2bcf0':('CVtable_012b44b8','CVtable_012b44a8'),'00c2bd40':('CVtable_012b44c0','CVtable_012b44a8'),'00c2cb80':('CParam_012b4664','CVtable_012b465c'),'00c36340':('CParam_012b50d4','CVtable_012b50c4'),'00c36390':('CParam_012b50dc','CVtable_012b50c4'),'00c363e0':('CVtable_012b50e4','CVtable_012b50c4'),'00c36db0':('CParam_012b51c8','CResourceWorldVisitor'),'00c36e00':('CVtable_012b51d0','CResourceWorldVisitor'),'00c36e50':('CParam_012b51d8','CResourceWorldVisitor'),'00c37bf0':('CSliderVisitor_00c37bf0','CVtable_012b527c'),'00c0ea70':('CTorrentVisitor_00c0ea70','CVtable_012b2238'),'00c102b0':('CClickVisitor_00c102b0','CVisitorBase_00c19d90'),'00c14d80':('CParam_012b283c','CVtable_012b2834')}
def tgt(o,fn,a):
    """(offset, name, retail target) of every table use"""
    f=copies.func(o,fn); r=[]
    for off,nm,rt in copies.relocs(o,fn):
        if nm.startswith('??_7'):
            sec,val,end,scl=f; add=int.from_bytes(o.data(sec)[val+off:val+off+4],'little')
            r.append((nm,'%08x'%((int.from_bytes(pe.read(int(a,16)+off,4),'little')-add)&0xffffffff)))
    return r
if __name__=='__main__':
    for a,(c,b) in T.items():
        t=O=open(src[a],encoding='utf-8',errors='surrogateescape').read()
        m=re.search(r'(struct|class) (%s)\b([^;{]*)\{'%c,t)
        if not m: print(a,'hand'); proof.note('visit',a,'visitor base class','no patch','','',''); continue
        base='struct %s {   // the visitor interface; its inline destructor stores table %s\n    virtual void v00();\n    %s() { }\n    ~%s() { }\n};\n'%(b,'',b,b)
        base=base.replace(' stores table ',' stores this class\'s table')
        t=t[:m.start()]+base+'%s %s : %s {'%(m.group(1),c,b)+t[m.end():]
        o,e=compile(a,t,'visit')
        if not o: print(a,'not compiled',e[:2]); proof.note('visit',a,'visitor base class','no',str(e)[-150:],'',''); continue
        own=proof.check(a,o); u=tgt(o,selfn[a],a)
        print(a,own,u)
        ok=own=='equal' and any(n=='??_7%s@@6B@'%b and rowsof is not None for n,x in u)
        proof.note('visit',a,'visitor base class','yes',own,' ; '.join('%s at %s'%x for x in u),'patches/%s.visit.diff'%a)
        open(ME+'/patches/%s.visit.diff'%a,'w',errors='surrogateescape').write(''.join(difflib.unified_diff(O.splitlines(1),t.splitlines(1),'a/'+os.path.relpath(src[a],W),'b/'+os.path.relpath(src[a],W))))
    proof.save()
