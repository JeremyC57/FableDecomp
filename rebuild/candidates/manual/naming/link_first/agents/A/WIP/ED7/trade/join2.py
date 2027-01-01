"""join2.py OUTDIR [+SWITCH|-SWITCH|!addr ..] : tc_inventory_trade.cpp out of the landed rows in the order of FableWin.pdb's line records; compiles, gives each compiler error to its row, compares every function with Fable.exe.
env DECL = file with more file-level declarations."""
import sys,re,glob,os,subprocess; A=sys.argv[:]; sys.argv=['x','x','x']; import copies7 as K; from lib7 import *
SRC=W+'rebuild/src/compiled/00/'; o=A[1]; M=A[2:]; os.makedirs(o,exist_ok=True); L=os.environ['L']
T={p[-12:-4]:open(p,encoding='latin1').read().replace('\r','') for p in glob.glob(SRC+'5[9ab]/CTCInventoryTrade_*.cpp')+[SRC+'59/gapscan_sub0059b6ed_0059b6ed.cpp',SRC+'5a/global_Destval_005ac0ee.cpp',SRC+'5a/global_Destval_005ac0fe.cpp']}
LN={}
for l in open(L+'/trade/lines.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5 and q[4].lower()=='tc_inventory_trade.cpp': LN[q[6]]=int(q[2])
HAND={'0059b79a':('005a04f7','GetMenuBranchFromDefIndex'),'005a30a1':('005aceda','InitialiseBuyableItems'),'0059b6f4':('0059c747','GetCategoryIndexForTradeType'),'0059b777':('0059b777','ProcessButtonAReleased')}
leaf={}; skip={x[1:] for x in M if x[0]=='!'}; only={x[1:] for x in M if x[0]=='='}
for a,t in T.items():
    m=re.search(r'//\s*Leaf:\s*(\S+)',t); leaf[a]=m.group(1) if m else ''
for a in T:
    if not leaf[a].startswith('?'):
        q=[n for n,z in K.B.items() if a in z and '@CTCInventoryTrade@@' in n]; leaf[a]=q[0] if q else leaf[a]
leaf['0059b777']='?ProcessButtonAReleased@CTCInventoryTrade@@UAEXXZ'
def nm(a):
    s=leaf[a]
    return 'CTCInventoryTrade' if s.startswith('??0') else '~CTCInventoryTrade' if s.startswith('??1') else (re.match(r'\?(\w+)@',s) or [0,''])[1]
def body(a):
    src,n=HAND.get(a,(a,nm(a))); t=T[src]
    for x in re.finditer(r'^(?!//|[ \t#])[^\n;]*CTCInventoryTrade::%s\('%re.escape(n),t,re.M):
        k=t.find('{',x.start()); s=t.find(';',x.start())
        if k<0 or 0<s<k: continue
        j=t.index('\n}',x.start())+2 if t.find('}',k)>t.find('\n',k) else t.index('\n',k)
        r=re.sub(r'^(?:template<> )?(?:inline |FABLE_STLP_NOINLINE |__declspec\(noinline\) )+','',t[x.start():j]); break
    else: return None
    r=r.replace('(EInventoryCategoryIdentifier)','(NInventory::EInventoryCategoryIdentifier)'); r=re.sub(r'(?<![\w:])(INVENTORY_CATEGORY_IDENTIFIER_\w+)',r'NInventory::\1',r)
    return r if '+FABLE_RETAIL_CTHING_GETTC_EXPANDED' in M else re.sub(r'\b(Get|Peek)TC\((?:NInventory::)?TCI_\w+, *',r'\1TC(',r)
ROWS=[a for a in T if leaf.get(a,'').startswith('?') and not leaf[a].startswith('??_') and a not in skip and (not only or a in only)]; order=sorted(ROWS,key=lambda a:LN.get(leaf[a],99999)); nol=[a for a in order if leaf[a] not in LN]
b=T['005a94bd']; head=b[:b.index('void CTCInventoryTrade::OpenInventory()')]; head=head[:head.rindex('#pragma optimize("y",off)')]
D={'FABLE_RETAIL_CTHING_HASTC_FORCEINLINE','FABLE_RETAIL_TRADE_DESTRUCTOR_PASS33','FABLE_RETAIL_CTCINVENTORYTRADE_CTOR'}; NO=re.compile('STLP|GETTC_EXPANDED|CVECTORMAP|TEST_ACCESS|CCHARSTRING_SHOP|CCHARSTRINGDATA|SHOP_STRING|TRADECATEGORY_BODY|ITEMLISTS_INLINE|TARGET_GETTC|QUICK_MENU|SHOVE_STRING')
for a in ROWS: D|={x for x in re.findall(r'^\s*#define (FABLE_RETAIL_\w+)',T[a],re.M) if not NO.search(x)}
D|={x[1:] for x in M if x[0]=='+'}; D-={x[1:] for x in M if x[0]=='-'}
have=set(re.findall(r'^#define (\w+)',head,re.M)); head=''.join('#define %s\n'%x for x in sorted(D-have))+head
for x in M:
    if x[0]=='-': head=re.sub(r'^#define %s\b.*\n'%x[1:],'',head,flags=re.M)
inc=set(re.findall(r'#include "([^"]+)"',head))
for a in order:
    for h in re.findall(r'^#include "((?:engine|libpk)/[^"]+)"',T[a],re.M):
        if h not in inc: inc.add(h); head+='#include "%s"\n'%h
S='WEAPONS_SUBTITLE CLOTHES_SUBTITLE ITEMS_SUBTITLE SPEC_SUBTITLE BUY_SUBTITLE SELL_SUBTITLE WANTED_SUBTITLE CATEGORY_CHILD_SELL_LIST_STRING SELL_ITEM_ICON_STRING SELL_ITEM_DESC_STRING BUY_ITEM_ICON_STRING BUY_ITEM_DESC_STRING WANTED_ITEM_ICON_STRING WANTED_ITEM_DESC_STRING'.split()
head+='''using namespace NUISystem;
using NGameText::CDataBank;
CWideString FABLE_FASTCALL GFIntToWideString(long value);
namespace { extern CCharString %s; }
typedef std::map<NUISystem::CComponent*, std::pair<CWideString, long> > CSubtitleMap;
typedef std::map<NUISystem::CComponent*, NUISystem::CComponent*> CComponentMap;
typedef std::map<NUISystem::CComponent*, std::pair<long, long> > CComponentPairMap;
typedef std::map<NUISystem::CComponent*, NUISystem::CList*> CComponentListMap;
struct CTradeTypeCategory { long Ident; long CategoryIndex; };
extern CTradeTypeCategory g_TradeTypeCategories[2];
'''%', '.join(S)
if os.environ.get('DEFSTR'):
    X=[('SPEC_SUBTITLE','Spec_Subtitle')]+[('%s_SUBTITLE'%k.upper(),k+'_Subtitle') for k in 'Buy Sell Wanted Weapons Clothes Items'.split()]
    import glob as g_
    for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'): pass
    X=[]
    for a in '0121a935 0121a952 0121a96f 0121a98c 0121a9a9 0121a9c6 0121a9e3 0121aa00 0121aa1d 0121aa3a 0121aa57 0121aa74 0121aa91 0121aaae'.split():
        s=open(g_.glob(W+'rebuild/src/compiled/01/21/*_%s.cpp'%a)[0],encoding='latin1').read(); X.append(re.search(r'^CCharString (\w+\("[^"]*"(?:, -1)?\));',s,re.M)[1])
    i=head.index('namespace { extern CCharString WEAPONS'); j=head.index('\n',i); head=head[:i]+'namespace {\n'+''.join('CCharString %s;\n'%x for x in X)+'}'+head[j:]
if os.environ.get('DECL'): head+=open(os.environ['DECL']).read()
i=b.index('template<> inline bool CDefClassBase::GetSubDef<CHeroTitleDef>'); head+='#pragma optimize("s",on)\n'+b[i:b.index('\n}\n',i)+3]
i=b.index('template <class T> bool CBasicString<T>::operator==(const T* text) const'); head+=b[i:b.index('\n}\n',i)+3]+'#pragma optimize("s",on)\n'
out=head; nob=[]; at=[]
for a in order:
    r=body(a)
    if r is None: nob.append(a); continue
    at.append((out.count('\n')+1,a)); out+='// '+a+'\n'+r+'\n'
out+='#pragma optimize("sy",on)\n'; open(o+'/u.cpp','w').write(out); print(len(order),'rows,',len(at),'bodies; no body:',nob,'no line record:',[(a,nm(a)) for a in nol])
ob=o+'/u.obj'; os.path.exists(ob) and os.remove(ob); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1])
c=subprocess.run(['timeout','-k','2','40','nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',o+'/u.cpp',ob],cwd=W,capture_output=True,text=True,env=env); E={}
if not (c.stdout+c.stderr).strip(): print('NO OUTPUT, timeout')
for l in (c.stdout+c.stderr).split('\n'):
    m=re.search(r'u\.cpp\((\d+)\) ?: (.*)',l)
    if m: E.setdefault(next((a for n,a in reversed(at) if n<=int(m[1])),'head'),[]).append(m[2])
    elif 'error' in l: E.setdefault('headers',[]).append(l[-170:])
for a,e in E.items():
    e=[x for x in e if 'error' in x or 'see ref' in x]
    if e: print('ERR',a,nm(a) if a in leaf else '',len(e),'|',' || '.join(x[:170] for x in e[:2]))
if os.path.exists(ob):
    F=funcs(ob); eqn=0; reach=[]
    for n_,a in at:
        n=leaf[a]
        if n not in F: print('NOT WRITTEN',a,n[:80]); continue
        reach.append(n); w=K.eq(F[n][1],F[n][2],int(a,16)); eqn+=not w
        if w: print('NEQ',a,nm(a),w,len(F[n][1]))
    print('EQ',eqn,'of',len(at)); i=0
    while i<len(reach):
        for _,t,m in F[reach[i]][2]:
            if m in F and m not in reach: reach.append(m)
        i+=1
    for n in reach:
        if n in leaf.values(): continue
        Q=K.B.get(n,set()); s_,bb,rel=F[n]
        if not Q: print('  no address',len(bb),n[:120]); continue
        v=min((K.eq(bb,rel,int(q,16)),q) for q in Q)
        if v[0] or s_!=2: print('  copy',v[1],'STRONG' if s_!=2 else '',v[0] or 'EQ',len(bb),n[:110])
    Y_,sec_=parse(ob); E_=sorted((n,sec_[s]) for n,v,s,c,i in Y_ if n.startswith('_$E') and s>0 and c in(2,3)); AD='0121a935 0121a952 0121a96f 0121a98c 0121a9a9 0121a9c6 0121a9e3 0121aa00 0121aa1d 0121aa3a 0121aa57 0121aa74 0121aa91 0121aaae'.split()+['01228f25','01228f2f','01228f39','01228f43','01228f4d','01228f57','01228f61','01228f6b','01228f75','01228f7f','01228f89','01228f93','01228f9d','01228fa7']
    def m_(b,rel): 
        b=bytearray(b)
        for o,_,_ in rel: b[o:o+4]=b'\0'*4
        return bytes(b)
    if E_: print('start-up and exit functions:',len(E_),'equal to a shape at the 28 addresses:',sum(any(m_(rd(int(a,16),len(z[1])),z[2])==m_(z[1],z[2]) for a in AD) for n,z in E_),[ (n,len(z[1])) for n,z in E_][:3])
