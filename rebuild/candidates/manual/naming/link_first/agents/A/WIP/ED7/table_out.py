"""table_out.py : $KEEP/CURE_TABLE.tsv for main, from CURE2.tsv: one line per row with holder, pass, worst behaviour of its open pairs; prints the counts"""
import os,sys,collections
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]
import curetable as C
L=os.environ['L']+'/cure/'; H={}
for l in open(L+'holder.txt'):
    q=l.split()
    if len(q)>1 and len(q[0])==8: H[q[0]]=q[1]
full=int(open(L+'fullpass_lines.txt').read()); X=[l.rstrip('\n').split('\t') for l in open(L+'CURE2.tsv')]; seen={}
for i,q in enumerate(X[1:],2): seen[q[0]]=(i,q)      # a row that was run again: the last line counts
S2=set(open(L+'second.txt').read().split()) if os.path.exists(L+'second.txt') else set()
o=open(os.environ['KEEP']+'/CURE_TABLE.tsv','w'); o.write('''# Cure table of ED2, 2026-12-24: used copies (references_in_object > 0) that differ from their landed home; scope RS4 USED_COPIES.tsv, results "not in retail" and "shape only, call targets differ"; ~CSpawnedFuncBase left out. No row was edited.
# A setting is kept only when the own function and all class tables stay as at HEAD (bytes and relocation names), no landed copy that was right gets worse, no new undefined name without a landed home appears, and more pairs are cured.
# A pair is cured when the copy has the home's bytes and relocation names, or "(gone)": the object holds no copy any more and calls the landed home by name.
# Settings: text:HOME = the member's own text as in the landed home; decl:inc|own[:HOME] = "template <> RET NAME(ARGS);" behind the includes | before the own function, so the object emits no copy; a:|b:|c:MACRO = an opt-in the shared headers already have
#   (a: defined at the top; b: also its header read before the row's pragma lines; c: the row's pragma lines moved behind the includes); pragma:XY = optimize state for the headers (X) and at the end of the file (Y): s size, f size without frame, t speed, d default, k kept, own state set back.
# pass all = every setting tried; first = only text, decl, and the opt-ins and pragmas that had been right for the same home in another row (result says how many were not tried).
# Limits: a trial stops after 4 times the row's own compile time (at least 10 s), a row after 200 s of trials. An opt-in or pragma that was never right for a home in 4 to 8 rows is not tried again for that home. holder: newest claim line of the three branches.
# other_landed_equal can be below 0 where a wrong copy outside the pair list is gone too. homes_not_cured: * = the bytes are the home's, only a call target has another name.
''');o.write('row\tholder\tpass\tbehaviour\tresult\tsetting\tpairs_cured\tpairs_not_cured\tother_landed_better\tother_landed_equal\tother_landed_worse\tunlanded_copies_changed\tcured_by\thomes_not_cured\n')
T=collections.Counter(); P=collections.Counter(); B=collections.Counter()
for a,(i,q) in sorted(seen.items(),key=lambda x:(H.get(x[0],'?')!='free',min(C.O_.index(y[2]) for y in C.P[x[0]]),x[0])):
    q=q+['']*(12-len(q)); ps='all' if i<=full or a in S2 or 'not tried' not in q[2] else 'first'; b=C.O_[min(C.O_.index(y[2]) for y in C.P[a])]; h=H.get(a,'?'); q[6]=str(int(q[6])+q[10].count('(gone)')) if q[6] else ''; r=q[2].split(' (')[0].split(':')[0]
    o.write('\t'.join([a,h,ps,b,q[2][:160],q[1],q[3],q[4],q[5],q[6],q[7],q[8],q[10],q[9]])+'\n'); T[h,r]+=1
    for x in q[10].split('; '):
        if ' by ' in x: B[x.split(' by ')[1].split(':')[0].split(' ')[0]]+=1
    P[h,'cured']+=int(q[3] or 0); P[h,'open']+=int(q[4] or 0)
o.close(); print(len(seen),'rows of',len(C.P)); [print(k,v) for k,v in sorted(T.items())]; print(dict(P)); print('means',dict(B)); print(os.path.getsize(os.environ['KEEP']+'/CURE_TABLE.tsv'),'bytes')
