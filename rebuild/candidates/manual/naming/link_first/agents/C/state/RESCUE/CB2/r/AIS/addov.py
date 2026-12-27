# addov.py KIT : for each wrong slot of bad.tsv declare the class's own override (PDB name and letter): an existing switch of the header where one gives it, else a new block FABLE_RETAIL_<CLASS>_OVERRIDES behind the constructor's _IMPLICIT_CTOR block.
# Edits inc/engine/<Class>.h and e/<Alloc>.cpp; prints what needs a look. Run once per kit.
import re,sys,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; DO='-n' not in sys.argv; R=S+'lanes/CB2/r/%s/'%K
SIG={'Initialise':('void','CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name',''),'OnActivate':('void','',''),'InitCreaturePosition':('bool','',''),'AllowPriorityOverlap':('bool','',''),
 'IsStillValid':('bool','',' const'),'GetDebugText':('const CCharString*','',' const'),'IsTimingCritical':('bool','',' const'),'GetStateGroupType':('EAIStateGroupType','',' const'),'Cleanup':('void','',''),'OnReplace':('void','',''),'IsRunnable':('bool','',''),'Update':('void','',''),
 'InitStateGroup':('void','const CWorld& world, CThingAICreature& creature',''),'IsStateGroupStillValid':('bool','',' const')}
PN=set()
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for m in re.finditer(r'\?\w+@CAIStateGroup\w*@@[MU][AB]E\S*',open(S+'wt_cb2_g/ghidra_out/%s.tsv'%f,errors='replace').read()): PN.add(m[0])
by=collections.OrderedDict()
for l in open(R+'bad.tsv'):
    q=l.rstrip('\n').split('\t'); by.setdefault((q[0],q[2]),[]).append(q)
for (c,al),qs in by.items():
    hp=R+'inc/engine/%s.h'%c; t=open(hp).read(); ap=R+'e/%s.cpp'%al; a=open(ap).read(); U=c.upper(); new=[]; sw=[]
    for q in qs:
        fn=(q[6] or q[5]).split(';')[0].split('@')[0].strip('?').split('_')[-1]
        pn=sorted({x for x in PN if x.startswith('?%s@%s@@'%(fn,c))})
        if len(pn)!=1: print('LOOK',c,q[3],fn,'PDB names',pn)
        let=pn[0].split('@@')[1][0] if pn else 'U'
        if pn and q[5]==pn[0]: continue   # declared already; only the home has another name
        w=None; st=[]
        for l in t.split('\n'):
            m=re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',l)
            if m:
                k,x=m[1],m[2].split('//')[0].strip()
                if k in('ifdef','ifndef','if'): st.append((k,x))
                elif k in ('else','elif'): st[-1]=('not',st[-1][1])
                else: st.pop()
            elif re.search(r'\b%s\s*\('%fn,l.split('//')[0]) and w is None: w=[x for k,x in st if k=='ifdef']; bad=[k for k,x in st if k not in('ifdef',) and not x.endswith('_H')]
        if fn not in SIG: print('LOOK no signature',c,fn); continue
        if w and U in w[-1] and not bad: sw+=[x for x in w if x not in a and x not in sw]
        elif w: print('LOOK',c,q[3],fn,'declared behind',w,bad); 
        else:
            r,ar,cq=SIG[fn]; new.append((int(q[3]),let,'    virtual %s %s(%s)%s;'%(r,fn,ar,cq),q[4]))
    if new:
        s='FABLE_RETAIL_%s_OVERRIDES'%U
        if s in t: s+='_SLOTS'
        b='#ifdef %s   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs\n'%s; cur=''
        for n,let,d,ad in sorted(new):
            v={'M':'protected:\n','U':'public:\n'}[let]
            if v!=cur: b+=v; cur=v
            b+='%-80s // slot %-2d 0x%s\n'%(d,n,ad.upper())
        b+='public:\n#endif\n'
        m=[x for x in re.finditer(r'(?ms)^#ifndef FABLE_RETAIL_%s_IMPLICIT_CTOR\b.*?^#endif[^\n]*\n'%U,t)]
        if not m: print('LOOK no ctor block',c); continue
        for x in reversed(m): t=t[:x.end()]+b+t[x.end():]
        sw.append(s); print(c,'blocks',len(m),'new',[x[2].split('(')[0].split()[-1] for x in new])
    if sw:
        i=a.index('#include "engine/%s.h"'%c); a=a[:i]+''.join('#define %s\n'%x for x in sw)+a[i:]; print('   ',c,'switches',[x.replace('FABLE_RETAIL_','') for x in sw])
    if DO: open(hp,'w').write(t); open(ap,'w').write(a)
