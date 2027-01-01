"""var.py [list|START]: wrong variants of the unit 0x005A04F7. Each has one mistake in one function; the unit is compiled and the function's own test is run on the object, which
must say FAIL. To save compiles one object holds mistakes in several functions of which none calls another. Result: variants.tsv: number, row, result, line, mistake."""
import os,sys,re,subprocess
from runall import *
U=K+'st/rebuild/src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp'; C=open(U,encoding='latin1').read(); ORDER=[l.split()[0] for l in open(K+'leaf.txt')]
NAME={l.split()[0]:re.match(r'\?(\w+)@',l.split()[1])[1] for l in open(K+'leaf.txt')}
B={}
for a in ORDER:
    h=re.search(r'(?m)^// 0x%s, line \d+:'%a.upper(),C).start(); i=C.index('\n{\n',h)+3; B[a]=(i,C.index('\n}\n',i)+1)
CALLS={a:{b for b in ORDER if b!=a and NAME[b]!=NAME[a] and re.search(r'(?<![\w>.])%s\('%NAME[b],C[slice(*B[a])])} for a in ORDER}
def down(a,s=None):
    s=set() if s is None else s
    for b in CALLS[a]:
        if b not in s: s.add(b); down(b,s)
    return s
DOWN={a:down(a) for a in ORDER}; V=[]
def mask(t): return re.sub(r'//[^\n]*|"(?:[^"\\]|\\.)*"',lambda m:'~'*len(m[0]),t)
SW=[('MENU_TYPE_CLOTHING','MENU_TYPE_WEAPONS'),('MENU_TYPE_WEAPONS','MENU_TYPE_ITEMS'),('MENU_TYPE_ITEMS','MENU_TYPE_CLOTHING')]
SW+=[('TotNum%s%s'%(x,k),'TotNum%s%s'%(y,k)) for k in('ToSell','ToBuy','Wanted') for x,y in(('Clothes','Weapons'),('Weapons','Items'),('Items','Clothes'))]
SW+=[(x+'_SUBTITLE',y+'_SUBTITLE') for x,y in(('SELL','BUY'),('BUY','WANTED'),('WANTED','SELL'),('CLOTHES','WEAPONS'),('WEAPONS','ITEMS'),('ITEMS','CLOTHES'),('SPEC','ITEMS'))]
SW+=[(x,y) for x,y in(('SellListsByCategory','BuyListsByCategory'),('BuyListsByCategory','WantedListsByCategory'),('WantedListsByCategory','SellListsByCategory'),('NumSellableThings','NumBuyableThings'),('NumBuyableThings','NumWantedThings'),('NumWantedThings','NumSellableThings'),('ItemsToBuy','ItemsToSell'),('ItemsToSell','ItemsToBuy'),('IsBarberShop','IsTattooShop'),('IsTattooShop','IsTitleShop'),('IsTitleShop','IsBarberShop'),('GetCurrentBuyPrice','GetCurrentSellPrice'),('GetCurrentSellPrice','GetCurrentBuyPrice'),('GetHairCardDef','GetTattooCardDef'),('.first','.second'),('.second','.first'))]
for a in ORDER:
    i,e=B[a]; t=C[i:e]; m0=mask(t); L=[]
    def add(x,y,n):
        ln=C.count('\n',0,i+x)+1; L.append((x,y,n,ln,C.split('\n')[ln-1].strip()[:110]))
    def neg(s):                     # a comparison the other way round, without an operator that the unit does not have: !(a == b)
        k=0; d=0
        for j in range(s.index(' ')-1,-1,-1):
            d+=(s[j] in ')]')-(s[j] in '([')
            if d<0: k=j+1; break
        r=s[k:]; d=0; e=len(r)
        for j in range(r.index(' ')+4,len(r)):
            d+=(r[j] in '([')-(r[j] in ')]')
            if d<0: e=j; break
        return s[:k]+'!('+r[:e]+')'+r[e:]
    for p,f in((r'[\w.>\[\]()*-]+ (?:==|!=) [\w.>()-]+',neg),(r'(?<=[\w)]) < (?=[\w(])',lambda s:' <= '),(r'(?<=[\w)]) > (?=[\w(])',lambda s:' >= '),(r' <= ',lambda s:' < '),(r' >= ',lambda s:' > '),(r' && ',lambda s:' || '),(r' \|\| ',lambda s:' && '),(r'!(?=[\w(])',lambda s:''),(r' \+= ',lambda s:' -= '),(r' -= ',lambda s:' += '),(r'(?m)(?<=^)(\s+|.*: +)\+\+(?=\w)',lambda s:s[:-2]+'--'),(r'(?<![\w.])\d+(?![\w.])',lambda s:str(int(s)+1)),(r'\btrue\b',lambda s:'false'),(r'\bfalse\b',lambda s:'true'),
      (r'(?m)^[ \t]+(?!return|delete|else|if|for|while|switch|case|goto|break)[\w>\-.\[\]()]+\([^{}\n]*\);$',lambda s:''),(r'(?m)^[ \t]+(?!return|case)[\w>\-.\[\]]+(?:\([^()\n]*\))?[\w>\-.\[\]]* [+\-]?= [^{}\n]*;$',lambda s:'')):
        for m in re.finditer(p,m0): add(m.start(),m.end(),f(m[0]))
    for x,y in SW:
        for m in re.finditer(re.escape(x)+r'\b' if x[0]=='.' else r'\b%s\b'%re.escape(x),m0): add(m.start(),m.end(),y)
    for m in re.finditer(r'"((?:[^"\\]|\\.)*)"',re.sub(r'//[^\n]*',lambda m:'~'*len(m[0]),t)): add(m.start(),m.end(),'"%sZ"'%m[1][:-1])
    for q in L: V.append((a,)+q)
if 'list' in sys.argv:
    from collections import Counter; c=Counter(v[0] for v in V); print(len(V),dict(c)); print({a:len(DOWN[a]) for a in ORDER}); sys.exit()
PART=int(os.environ.get('PART','0')); OF=int(os.environ.get('OF','1')); D=K+'uv%d'%PART; os.environ['RUN_MAX']='12'; os.makedirs(D,exist_ok=True); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'st/rebuild/include')
ONLY={int(l.split('\t')[0]) for l in open(os.environ['ONLY'],encoding='latin1') if l[0].isdigit()} if 'ONLY' in os.environ else set()   # ONLY=file: just the variants whose numbers start its lines
RES={}; OUT=K+('variants_%d.tsv'%PART if OF>1 else 'variants.tsv')
if os.path.exists(OUT) and 'new' not in sys.argv: RES={int(l.split('\t')[0]):l.split('\t')[2] for l in open(OUT,encoding='latin1') if l[0].isdigit()}
a9=sys.argv; sys.argv=['x','x','x']; from lib7 import funcs; sys.argv=a9
LEAF=dict(l.split()[:2] for l in open(K+'leaf.txt')); BASE=funcs(K+'u.obj')
def build(ks,tag='u'):
    t=C
    for s,e,n in sorted(((B[V[k][0]][0]+V[k][1],B[V[k][0]][0]+V[k][2],V[k][3]) for k in ks),reverse=True): t=t[:s]+n+t[e:]
    f=D+'/%s.cpp'%tag; o=D+'/%s.obj'%tag; open(f,'w',encoding='latin1').write(t); os.path.exists(o) and os.remove(o)
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=env,capture_output=True); return o if os.path.exists(o) else None
def go(ks):
    import time; t0=time.time(); go1(ks); print('%.1f s'%(time.time()-t0),[V[k][0] for k in ks],flush=True)
def go1(ks):
    o=build(ks)
    if not o:
        if len(ks)==1: RES[ks[0]]='NO_OBJECT'; return
        m=len(ks)//2; go1(ks[:m]); go1(ks[m:]); return
    G=funcs(o)
    for k in ks:
        if G.get(LEAF[V[k][0]])==BASE[LEAF[V[k][0]]]: RES[k]='SAME_CODE'; continue      # bytes and call targets of the row's function are the unit's: no mistake
        RES[k]=run(V[k][0],o,D+'/w'+V[k][0]).split(' ')[0].split('\n')[0]
    if len(ks)>1 and any(RES[k]=='LINK_FAIL' for k in ks): m=len(ks)//2; go1(ks[:m]); go1(ks[m:])      # a mistake that needs a new function from outside
def save(): open(OUT,'w',encoding='latin1').write(''.join('%d\t%s\t%s\tline %d\t%s: %s -> %s\n'%(k,V[k][0],RES[k],V[k][4],V[k][5],C[B[V[k][0]][0]+V[k][1]:B[V[k][0]][0]+V[k][2]].strip()[:60],V[k][3].strip() or '(nothing)') for k in sorted(RES)))
if __name__=='__main__':
    todo={a:[k for k,v in enumerate(V) if v[0]==a and k not in RES and k%OF==PART and (not ONLY or k in ONLY)] for a in ORDER}; import time; n=0
    while any(todo.values()):
        pick=[]
        for a in sorted(ORDER,key=lambda a:-len(todo[a])):
            if todo[a] and not any(a in DOWN[b] or b in DOWN[a] for b in pick): pick.append(a)
        go([todo[a].pop(0) for a in pick]); n+=1
        if n%10==0: save(); print(time.strftime('%T'),n,'objects',len(RES),'of',len(V),flush=True)
    save(); from collections import Counter; print('end',Counter(RES.values()))
