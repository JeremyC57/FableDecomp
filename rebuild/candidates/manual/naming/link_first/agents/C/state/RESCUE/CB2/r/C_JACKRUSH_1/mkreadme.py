# mkreadme.py : readme.txt of C_JACKRUSH_1 (tables from vt6/head_*, now_*; lcl.tsv, HAND0.tsv)
import re,sys,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K='C_JACKRUSH_1'; M=L+'r/%s/'%K
sys.path.insert(0,L+'tools'); import swlist,pdbset
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper()
def tabs(k):
    D={}
    for a in rows:
        f=M+'vt6/%s_%s.txt'%(k,a)
        if not os.path.exists(f): continue
        cur=None
        for l in open(f):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); D[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): D[cur][3]+=1
            elif re.match(r'\S+\.obj (\?\?_7\S+) ',l): m=re.match(r'\S+\.obj (\?\?_7\S+) (.*)',l); D[(a,'?'+m[1])]=[m[1],0,'BAD',0]; cur=None
    return D
H,N=tabs('head'),tabs('now'); by=collections.OrderedDict(); left=[]
for (a,t),v in sorted(N.items(),key=lambda x:(x[0][1],x[0][0])):
    if v[2]!='OK': left.append((a,t,v)); continue
    h=H.get((a,t)); q=by.setdefault((t,v[0],v[1]),[[],set(),set()]); 
    if h is None or h[2]!='OK' or h[0]!=v[0]: q[0].append(a); q[1].add('-' if h is None else h[1]); q[2].add('none' if h is None else h[0])
def nm(s): return s[4:-5]
out='| Table | Class | Slots in Fable.exe | Rows whose object has it right now and had not at HEAD | Name or state at HEAD |\n|---|---|---|---|---|\n'; n=0
for (t,s,w),(r,hs,hn) in by.items():
    if not r: continue
    n+=1; out+='| %s | `%s` | %d | %s | %s |\n'%(u(t),nm(s),w,' '.join(map(u,r)),', '.join('not under this address' if x=='none' else ('`%s`'%nm(x) if x!=s else 'wrong or short') for x in sorted(hn)))
print('tables',n,'left BAD',left)
HN=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]
npl='| Row | Local classes at HEAD that are gone |\n|---|---|\n'+''.join('| %s | %s |\n'%(u(q[0]),q[1]) for q in lc if q[1]!='-')
open(M+'readme.txt','w').write(f'''[title]
The class table of CCombatAction_StrikeResponseJackOfBladesIntoRush has its 81 functions under their real names
[intro]
Account C link-first kit, from A's list of wrong class tables. No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** 0x008C2530 (the constructor) and 0x008C3C10 (Clone) wrote local classes with one virtual function. So their objects held the class table 0x012808EC with 1 slot in place of 81. They take the shared headers now. 0x008C3A70, 0x008C3A80 and 0x008C3A90 were free functions with made-up names; they are functions of the class and stand in the table. 0x008C3B10, slot 0 of the table, was landed as a free function under a made-up name; the compiler writes it with the table, so it is a thin row of 0x008C2530 now, with the same bytes.

**Tables, before and after.** {n} table, read in Fable.exe up to the next word that is no code address.

{out}
**Local classes replaced by the shared headers.**

{npl}
**Names of the kit's own rows.** {pdbset.sentence(HN)}

{ren}
0x008C3C10 calls the copy constructor of CCombatAction_GenericStrikeResponseBase (0x006F83C0) under its real name now; before it had a made-up class for it. That was the open caller of C_IPTR_3, so this kit goes after it.

**Header.** engine/CCombatAction_StrikeResponseJackOfBladesIntoRush.h gets one switch, off by default: FABLE_RETAIL_VT_CCOMBATACTION_STRIKERESPONSEJACKOFBLADESINTORUSH, with the constructor and the other virtual functions of the class. Only the rows of the kit set it.

**Tests.** The tests of 0x008C3A70, 0x008C3A80 and 0x008C3A90 call a virtual member function in place of the free function; they check the same value as before. The other three are not changed. All six pass.
[open]
- Nothing.
[subject]
land: the class table of CCombatAction_StrikeResponseJackOfBladesIntoRush has its whole list of functions
[body]
The constructor and Clone of this strike response wrote a class table with one function in place of 81, and four functions of the table were landed as free functions with made-up names. All six rows use the shared class now. No function changes.
''')
