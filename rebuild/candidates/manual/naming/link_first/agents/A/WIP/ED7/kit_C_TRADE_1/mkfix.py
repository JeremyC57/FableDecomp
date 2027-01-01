"""mkfix.py : tests/00/5a/CTCInventoryTradeFixture.h out of the landed test of 0x005AF64E (its log, objects, memory, texts) and the stand-ins of everything the unit 0x005A04F7 leaves outside"""
import os,re,subprocess
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_TRADE_1/'
s=subprocess.run(['git','-C',W,'show','HEAD:rebuild/tests/00/5a/CTCInventoryTrade_BuyItem_005af64e_test.cpp'],capture_output=True,check=True).stdout.decode().split('\n')
find=lambda p,a=0: next(i for i in range(a,len(s)) if s[i].startswith(p))
A=s[find('#include <stdio.h>'):find('CALL0(GetUIInventoryCategory')]; H=s[find('// Every kind of parameter'):find('struct Case')]
# resolve OWN_NAMES
o=[]; st=[]
for l in A:
    if l.strip()=='#ifdef OWN_NAMES': st.append(True); continue
    if st and l.strip()=='#else': st[-1]=False; continue
    if st and l.strip()=='#endif': st.pop(); continue
    if all(st): o.append(l)
A=[l for l in o if not re.match(r'static void\* t_\w+\[',l) and not l.startswith('static void** Table') and not l.startswith('static bool Like') and not l.startswith('#define DEFTABLE')]
def drop(L,*names): return [l for l in L if not any(re.search(r'\b%s\('%n,l.split('{')[0]) and re.match(r'(static|extern)',l) for n in names)]
A=[l.replace("(o->name[n] && o->name[n] != '#')) continue;","(o->name[n] && o->name[n] != '#') || strchr(o->name + n, '.')) continue;") for l in A]
A=[l.replace('Answer(s.name, 7)','Answer(s.name, Usual(s.name, words, a[0]))').replace('static float g_float;','static long Usual(const char* name, const char* words, D first);          // the number that a call gives when the case does not say one\nstatic float g_float;') for l in A]
A=drop(A,'Rebalance','Item','Differs','Equals','EqualTexts','Shown','NewMap')
i=next(k for k,l in enumerate(A) if l.strip().startswith('default: Put("%ld", (long)a[i]);'))
A.insert(i,'''        case 'V': { long* v = *(long**)a[i]; Put("["); for (; v != ((long**)a[i])[1]; v += 2) Put(v == *(long**)a[i] ? "%ld*%ld" : " %ld*%ld", v[0], v[1]); Put("]"); break; }   // items with their numbers
        case 'B': { float* v = (float*)a[i]; Put("%g %g %g %g", v[0], v[1], v[2], v[3]); break; }''')
i=next(k for k,l in enumerate(A) if l.startswith('struct Sig'))
A.insert(i+1,open(K+'fx_tables.h').read().rstrip('\n'))
CALLS=s[find('CALL0(GetUIInventoryCategory'):find('// Every kind of parameter')-1]
EXT=[x for x in open(K+'tt/ext.txt').read().split() if x[0]=='?' and x[:4] not in('??2@','??3@')]
OLD=dict(re.findall(r'/alternatename:([^=]*)=@?(\w+?)(?:@\d+)?"',''.join(l+'\n' for l in s if l.startswith('#pragma')))) if 0 else dict(re.findall(r'/alternatename:([^=]*)=@(\w+)@\d+"','\n'.join(l for l in s if l.startswith('#pragma'))))
ST=open(K+'fx_stubs.h').read(); NEW=set(re.findall(r'CALL0?\((?:\d, )?(\w+),',ST))|set(re.findall(r'__fastcall (\w+)\(D',ST))
DATA={'?PMainGameComponent@CMainGameComponent@@1PAV1@A':'g_PMainGameComponent','?g_TradeTypeCategories@@3PAUCTradeTypeCategory@@A':'g_Categories','?PSoundManager@@3PAVCASoundManager@@A':'g_Sound','?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A':'g_Nothing'}
def target(x):
    if x in DATA: return '_'+DATA[x]
    if x in OLD: return OLD[x]
    n=re.match(r'\?(\w+)',x)[1] if x[1]!='?' else ''
    if n=='insert_unique': return 'InsertNumber'
    if n=='_M_insert': return 'InsertPairAt'
    if n=='erase': return 'EraseNodes'
    if n=='__copy_trivial': return 'MoveBytes'
    if x.startswith('?AddItem@'): return 'AddItem_2' if 'NJ_NJJ' in x else 'AddItem'
    if n in NEW: return n
    if n in OLD.values(): return n
    raise SystemExit('no stand-in for '+x)
T={x:target(x) for x in EXT}
SL=set(re.findall(r'\(void\*\)(\w+);',ST)); keep=set(T.values())|SL
CALLS=[l for l in CALLS if re.match(r'F?CALL0?\((?:\d, )?(\w+)',l) and re.match(r'F?CALL0?\((?:\d, )?(\w+)',l)[1] in keep]
H=[l for l in H if not l.startswith('#pragma') and not l.startswith('namespace {') and not l.startswith('static bool Quiet') and not l.startswith('static void Fill') and not l.startswith('    if (') and not l.startswith('static void Side') and not l.startswith('static void Special')]
H=drop(H,'CopyRegion','NoRegion','EndRegion','NoStateDef','CopyStateDef','NoState','CopyState','StateOf','EndResource','NumberOf','Shown','EndPointer','DropPointer','MakePointer','SetPointer','EndAll','States','AllStates','NoStates','CopyWhole','Numbers','Whom','Things','EndBody','Subject','WideText','JoinWideText','JoinTextWide','JoinCharText','UpperText','TextsDiffer','TextLength','PrintNumber','Whose','Narrow','AddTarget','EndActions','SetInsert','SetErase')
H=drop(H,'Told','IsParam','EndRing','Action','EndAction','EndHeld','ResetHolder')
H=[l.replace('else Action((D*)v);','else Value(v, 1);').replace('std::set<EClothingSuitPart>','The trees') for l in H if not l.startswith('// What an action') and not l.startswith('// Every kind of')]
H=[l for l in H if 'g_pointers' not in l and l.strip() and 'g_PMainGameComponent' not in l and not l.startswith('// Regions') and not l.startswith('// Everything that') and not l.startswith('// The copies that')]
open(K+'fx_keep.txt','w').write('\n'.join(H))
ALL='\n'.join(A+CALLS+H)+ST; N={}
for m in re.finditer(r'CALL(0?)\((?:(\d), )?(\w+),',ALL): N.__setitem__(m[3],0 if m[1] else int(m[2] or 0))
for m in re.finditer(r'__fastcall (\w+)\(([^)]*)\)',ALL):
    a=[x.strip().split()[0] for x in m[2].split(',')]; z=[x for x in a if re.match(r'A\d$',x)]; N[m[1]]=int(z[0][1]) if z else 0
PR='extern "C" D g_PMainGameComponent[16]; D g_PMainGameComponent[16]; extern "C" long g_Categories[6]; long g_Categories[6] = { 11, 0, 12, 1, 5, 99 };   // two, and a third one that nobody may read\nextern "C" D g_Sound; D g_Sound; extern "C" D g_Nothing[4]; D g_Nothing[4];\n'
PR+=''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%(x,y if y[0]=='_' else '@%s@%d'%(y,8+4*N[y])) for x,y in T.items())
t=open(K+'fx_head.h').read()+'\n'.join(A)+'\n'+'\n'.join(CALLS)+'\n'+'\n'.join(H)+'\n'+ST+PR+open(K+'fx_run.h').read()
d=K+'st/rebuild/tests/00/5a/'; os.makedirs(d,exist_ok=True); open(d+'CTCInventoryTradeFixture.h','w').write(t); print(t.count('\n'),'lines',len(t))
