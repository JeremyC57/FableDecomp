from final import *
from stagechk import SC
MAY=C.defaultdict(list)
for r in tsv(O+'read/MAY.tsv'):
    for k in re.findall(r'C_[A-Z0-9]+_\d+',r['kits'] or ''):MAY[k].append(r['address'])
T0={'C_GETSUBDEF_1':'written, all run (STATE_KITS_D1)','C_GETSUBDEF_2':'2 written, trial checks never finished','C_GETSUBDEF_3':'14 written, all pass, 6 rows want a better test','C_NMIX_1':'26 written, none run; 00c55270 to write; 14 g_pSal rows by object comparison','C_NSOUND_1':'0 (201 rows names only)','C_NSOUND_2':'56 written, all pass','C_NSOUND_3':'7 written and pass; 9 prepared ones open, 48 rows names only'}
if __name__=='__main__':
    rows=tsv(SW+'DEPS.tsv');cols=list(rows[0])
    extra=['tests_state_of_begun_kits','prepared_texts_that_conflict_with_HEAD','shared_texts_that_conflict_with_an_earlier_kit','MAY_rows']
    for r in rows:
        k=r['kit'];r['tests_state_of_begun_kits']=T0.get(k,'-')
        if k in T0:r['tests_to_write_low']=r['tests_to_write_high']='see state'
        c=[fa(f) or os.path.basename(f) for f,x in SC.get(k,[]) if x=='conflict'];r[extra[1]]='%d %s'%(len(c),' '.join(sorted(c))) if c else 0
        d=[(a,b,f) for (a,b,f),x in RES.items() if b==k and x.startswith('conflict ') and a not in LANDED];r[extra[2]]=len({f for a,b,f in d});r[extra[3]]=len(MAY.get(k,()))
    with open(SW+'DEPS.tsv','w') as f:
        f.write('\t'.join(cols+extra)+'\n')
        for r in rows:f.write('\t'.join(str(r[c]) for c in cols+extra)+'\n')
    print('conf',[(r['kit'],r[extra[1]],r[extra[2]],r['MAY_rows']) for r in rows if r[extra[1]] or r[extra[2]] or r['MAY_rows']])
    lo={};L=[r for r in rows if r['tests_to_write_low'] not in('see state',)]
    print('low',sum(int(r['tests_to_write_low']) for r in L),'high',sum(int(r['tests_to_write_high']) for r in L))
    sc=[r for r in rows if r['kind'] in('scripted cures','proved cures')];print('of which cures',sum(int(r['tests_to_write_low']) for r in sc))
    # certain copies among the W rows
    c=C.Counter()
    for k in ME:
        if k in DONE or k in IN:continue
        W_={i for t,i in IT[k] if t=='W'}
        for f in ED[k]:
            if isrc(f) and fa(f) in W_:
                tf=TX.get(fa(f));c[kind(head(tf) or '') if tf else 'no test']+=1
    print('tests of W rows by kind',c)
    # name homes / copies: MAY home in one kit, wrong copy in a row of another
    M={r['address']:re.findall(r'C_[A-Z0-9]+_\d+',r['kits'] or '') for r in tsv(O+'read/MAY.tsv')};q=C.Counter()
    for l in open(S+'cr/tmp1/cp/ALL_WRONG.tsv'):
        x=l.split('\t')
        if x[1] in M:
            for b in KOF.get(x[0],()):
                for a in M[x[1]]:
                    if a!=b:q[a,b]+=1
    print('MAY home / copy in other kit',q.most_common(20))
    # joins
    free=[k for k in ME if k not in DONE and not pre[k] and not suc[k]]
    print('free',len(free),free);print('free in the order',sum(1 for k in ME if ORD[k]['needs kits']=='-'))
    def inter(a,b):
        h=[]
        for x,y in((a,b),(b,a)):
            for f in ED[x]:
                if ihdr(f):
                    n=[fa(g) for g in ED[y] if isrc(g) and (f in reach(g) or f in reach(g,text(y,g) or head(g)))]
                    if n:h.append((os.path.basename(f),y,len(n)))
        return len(ED[a]&ED[b]),h
    for a,b in(('C_NHARD_6','C_NHARD_10'),('C_NHARD_6','C_NHARD_19'),('C_NHARD_10','C_NHARD_19'),('C_NHARD_1','C_NHARD_17'),('C_NHARD_7','C_NHARD_12'),('C_NENGINE_2','C_NENGINE_3'),('C_GETSUBDEF_2','C_GETSUBDEF_3'),('C_NHARD_1','C_NSTL_1'),('C_WSCRIPT_1','C_WSCRIPT_2'),('C_WSCRIPT_3','C_WSCRIPT_4'),('C_NCURE_20','C_NCURE_21'),('C_NCURE_6','C_NCURE_11'),('C_NCURE_1','C_NCURE_12'),('C_NTEXT_1','C_NTEXT_2')):
        s=ED[a]|ED[b];print(a,b,'rows',sum(map(isrc,s)),'hand files',sum(1 for x in(a,b) for f in HOW[x] if f in ED[x]),'shared, readers',inter(a,b))
    for w in ['CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN','CMAPINFO_ASSIGN_BODY','CRGBCOLOUR_EMPTY_CTOR_PASS27']:
        r=subprocess.run(['grep','-rl','FABLE_RETAIL_'+w,O+'ready',O+'hdr',H+'rebuild/include'],capture_output=True,text=True).stdout.split();print(w,[os.path.basename(x) for x in r][:5])
