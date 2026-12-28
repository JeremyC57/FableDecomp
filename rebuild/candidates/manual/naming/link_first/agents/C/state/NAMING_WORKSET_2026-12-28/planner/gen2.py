"""gen2.py: thin rows: a file whose decided name is a compiler-made destructor, or whose edit asks for a thin row, becomes the #include of the file that emits it. -> eng/cand2.pkl"""
from pick import *
TX={}
def flg_of(h):
    f=SXF[h];b=B_.get(f);return tuple(b['flags']) if b and b.get('flags') is not None and b['pre']==md(ready(f) or '') else flags(h)
OC=pickle.load(open(BD+'cand1.pkl','rb')) if os.path.exists(BD+'cand1.pkl') else {}
OC={f:[z for z in v if re.search(r'#include "(?:\.\./)+0[01]/',z[1])] for f,v in OC.items()};OC={f:v for f,v in OC.items() if v}
def main():
    H=how();CD={};inc=re.compile(r'(?:src/compiled/)?((?:00|01)/[0-9a-f]{2}/\w+_([0-9a-f]{8})\.cpp)');n=collections.Counter()
    ctor=collections.defaultdict(list)
    for a,x in own.items():
        m=re.match(r'\?\?0(.+@@)[A-Z]',DEC.get(a) or x or '')
        if m and a in SXF:ctor[m[1]].append(a)
    for f in H:
        a=Q.fa(f)
        if not a or '/src/' not in f or a not in DEC:continue
        R=DEC[a];cur=current(f)[0];ws=[w for A,_,w in H[f] if A==a]
        if cur is None or INCS.search(cur):continue
        th=[w for w in ws if re.search(r'thin row|Option S|THIN',w)];m=re.match(r'\?\?_G(.+@@)U',R)
        if not th and not m and f not in OC:continue
        hs=[]
        for w in th:
            for p,h in inc.findall(w):
                if h!=a and h in SXF:hs.append(h)
            for h in re.findall(r'(?:thin row|unit) (?:of|on|over|0x)?[^.;]{0,30}?(?:0x)?([0-9a-fA-F]{8})',w):
                h=h.lower()
                if h!=a and h in SXF:hs.append(h)
        if m:hs=[h for h in hs if not (own.get(h) or '').startswith('??_G')]+ctor.get(m[1],[])
        C_=[]
        for h in list(dict.fromkeys(hs))[:5]:
            ti=next((l for l in cur.split('\n') if l.startswith('//') and 'Leaf:' not in l),None)
            q=m and re.findall(r'\w+',m[1]);cl='::'.join(reversed(q)) if q and '?' not in m[1] else None
            title="// %s::`scalar deleting destructor'(unsigned int)"%cl if cl else ti or '// thin row'
            rt=next((l for l in cur.split('\n') if re.match(r'// Retail:.*0x%s'%a,l,re.I)),'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.'%a.upper())
            x='%s\n// Leaf: %s\n%s\n// Unit: thin row of 0x%s: that file writes the class table and with it this function.\n#include "../%s"\n'%(title,R,rt,h.upper(),SXF[h][len('rebuild/'):]) if m else '%s\n// Leaf: %s\n%s\n// Unit: thin row of 0x%s: that file holds this function.\n#include "../%s"\n'%(title,R,rt,h.upper(),SXF[h][len('rebuild/'):])
            C_.append(('thin row of '+h,x,flg_of(h)))
        for o_,x_,*_ in OC.get(f,()):                                          # the library's thin rows with a path from the row's own folder
            m_=re.search(r'#include "(?:\.\./)+((?:00|01)/\w\w/\w+_(\w{8})\.cpp)"',x_)
            if m_ and m_[2] in SXF:
                y_=re.sub(r'#include "(?:\.\./)+(?=(?:00|01)/)','#include "../src/compiled/',x_)
                C_.insert(0,(o_,y_,flg_of(m_[2])))
        n[bool(C_),bool(m)]+=1
        if C_:CD[f]=C_
    pickle.dump(CD,open(BD+'cand2.pkl','wb'));print(len(CD),'files',n)
    return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'thin rows',6);pickle.dump(dict(L),open(BD+'log2.pkl','wb'));tally(H)
