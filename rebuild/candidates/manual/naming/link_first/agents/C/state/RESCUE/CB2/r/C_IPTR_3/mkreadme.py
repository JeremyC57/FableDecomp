# mkreadme.py : readme.txt of C_IPTR_3 (tables from vt6/head_*, now_*; lcl.tsv, HAND0.tsv)
import re,sys,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K='C_IPTR_3'; M=L+'r/%s/'%K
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
TESTS="No test changes. Every row's test was run with the new text and passes."
print('tables',n,'left BAD',left)
HN=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]
npl='| Row | Local classes at HEAD that are gone |\n|---|---|\n'+''.join('| %s | %s |\n'%(u(q[0]),q[1]) for q in lc if q[1]!='-')
open(M+'readme.txt','w').write(f'''[title]
Rows that wrote their own CIntelligentPointer take the shared one, third part: the last wrong class tables, with CCombatAction_GenericStrikeResponseBase and CCombatAction_GenericStrikeResponse
[intro]
Account C link-first kit, from A's list of wrong class tables (group IPTR). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** Fifteen rows wrote a pointer class of their own in place of CIntelligentPointer<T>. So their objects held its class table with a function too many (a made-up one before or in place of the deleting destructor, which is the only one in Fable.exe), or under another name. They take engine/CIntelligentPointer.h now; where the row's own CThing model stays, it gets its real base class CBaseObject (engine/CBaseObject.h, two virtual functions and the pointer at +0x04), which the shared pointer class needs, and the padding begins after it. The other six rows are the constructors of CCombatAction_GenericStrikeResponseBase, the constructor and the Clone function of CCombatAction_GenericStrikeResponse, and CCombatActionBase::SetTarget; they take the shared headers of these classes.

**Tables, before and after.** {n} tables, each read in Fable.exe up to the next word that is no code address.

{out}
**Local classes replaced by the shared headers.**

{npl}
**Names of the kit's own rows.** {pdbset.sentence(HN)}

{ren}
0x0097FBE0 is protected and takes the action by const reference in both PDBs; the parameter is not used, so no byte depends on it. The Clone function is private, const and virtual there, as in its neighbours. 0x007F8890 also calls CTCGraphicAppearance's two functions 0x004BE000 and 0x004BDE90 under their PDB names (in the namespace NGraphicAppearance, const), and 0x007CC2B0, 0x007F8890 and 0x0080CA20 call the real vector<CIntelligentPointer<CThing> >::push_back (0x004AD520). These three rows and their names come from CB3's unfinished draft C_LEFTOVER_2 (account C); 0x008678B0 was with ED1 before and was given to this kit.

**One home goes from strong to pick-any** (HOME_CHANGE.tsv, on A's list since 2026-12-25 16:04 UTC). 0x006F83C0 is the copy constructor of CCombatAction_GenericStrikeResponseBase. Both PDBs mark it as made by the compiler (attribute 0x103), and both have it in creature_action_register.obj, while the two constructors written by hand (0x008678B0, 0x00867950) are in combat_action_generic_response.obj. So the row writes it as the implicit copy constructor now; two unused functions in its file make the compiler write it out of line (`Fidelity: scaffolding, not retail`).

**No header changes.** engine/CCombatAction_GenericStrikeResponseBase.h and engine/CCombatAction_GenericStrikeResponse.h are used as they are, with switches they already have.

**Size-mode deleting destructor.** 0x006D5180 and 0x00730070 use CIntelligentPointer<CThingAICreature>, whose deleting destructor Fable.exe has as size-mode code (0x004D6931); they set the landed switch for it (FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32), so their copies equal the home.

**Tests.** {TESTS}
[open]
- The class table 0x012808EC of CCombatAction_StrikeResponseJackOfBladesIntoRush (0x008C2530, 0x008C3C10) stays short here: three of its functions (0x008C3A70, 0x008C3A80, 0x008C3A90) are landed as free functions with made-up names. 0x008C3C10 also calls the copy constructor 0x006F83C0 by the made-up name `??0CBase_006f83c0@@QAE@ABU0@@Z`, as at HEAD (OPEN_CALLERS.tsv). The class goes whole into C_JACKRUSH_1.
- 0x00883A30 and 0x008840B0 keep the made-up class name CIntelligentPointer_01238c6c: a class with a CIntelligentPointer<CThing> and a flag byte. Fable.exe has neither a call of the two nor a table of the class, so its name is not found yet.
- The rows of the same group whose tables are right (only the local class is not) are in C_IPTR_2.
[subject]
land: {n} class tables of CIntelligentPointer and of the generic strike response actions, {len(rows)} rows
[body]
These rows had classes of their own, so their objects held short class tables. They take the shared CIntelligentPointer and the shared action classes now, and two functions get their real names. No function changes.
''')
