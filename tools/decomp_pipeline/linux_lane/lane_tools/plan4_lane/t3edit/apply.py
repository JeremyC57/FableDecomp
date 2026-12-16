import sys,re,collections
T3=sys.argv[1]; ROOT=sys.argv[2]
P=ROOT+'/rebuild/candidates/manual/pending/'
e1=set()
for k in ('N1_E1A','N1_E1B','N1_E1C'):
    for l in open(P+'2026-12-15_plan3/%s/EXPECTED_MOVES.tsv'%k):
        f=l.rstrip('\n').split('\t')
        if re.match(r'^[0-9a-fA-F]{8}$',f[0]): e1.add(int(f[0],16))
r2=collections.defaultdict(list)
for l in open(P+'2026-11-25_nf424_r2_handback/T3_r2.txt'):
    f=l.rstrip('\n').split('\t')
    if len(f)>=3 and f[1].startswith('0x'): r2[f[2].strip()].append(int(f[1],16))
lines=open(T3).read().split('\n')
out=[]; struck=0; reworded=0; split=0
callee_rank={}
for l in open(sys.argv[3]):
    m=re.match(r'\| (0x[0-9A-F]{8}) \| (.*?) \| .*? \| \d+ \((.*)\) \|',l)
    if m: callee_rank[m.group(1)]=(m.group(2),m.group(3).split())
STANDIN=['0x008FDF0F','0x00451981','0x004519C2','0x007ACAC0','0x00A87140']
IDENT=['0x0099A300','0x009B02E0','0x00446BE0','0x00BC7B20']
for l in lines:
    f=l.split('\t')
    if len(f)>=4 and f[0]=='nf424' and f[1]=='family':
        lst=r2.get(f[2].strip(),[]); hit=[a for a in lst if a in e1]
        m=re.match(r'(\d+) deleting-destructor addresses',f[3])
        if hit and m:
            n=int(m.group(1)); left=n-len(hit)
            if left==0: struck+=1; continue
            f[3]=f[3].replace(m.group(0),'%d deleting-destructor addresses (%d at round 2; %d became E1 thin rows in N1_E1A / N1_E1B / N1_E1C, 2026-12-16)'%(left,n,len(hit)),1)
            reworded+=1; l='\t'.join(f)
    if len(f)>=4 and f[0]=='N1_E1A' and f[2]=='thin-row callee self first':
        old=set(f[1].split())
        def rows(cs): return [r for c in cs for r in callee_rank[c][1]]
        nos=[c for c in callee_rank if c not in STANDIN+IDENT]
        groups=[('thin-row callee self first: stand-in self',STANDIN,'the landed callee destructor row has a stand-in or wrong self (%s); respell it to the PDB destructor the parents bind, then the E1 rows thin-row. 0x008FDF0F (@FableDestVal_008fdf0f@4 -> ??1CAIStateGroup_MazeBase@@UAE@XZ) alone frees 8.'),
                ('thin-row callee self first: identity',IDENT,'the callee self is a real PDB name of a different class (%s: base or sibling destructor) where the parents bind another class\'s destructor; read retail for which class the callee is, one ruling each, then the E1 rows thin-row or stay.'),
                ('thin-row callee self first: no callee row',nos,'the callee address (%s) has no landed row or self line; each needs a landed row (or a T3 line of its own) before the E1 rows thin-row.')]
        allr=set()
        for unit,cs,why in groups:
            rs=rows(cs); allr|=set(rs)
            out.append('\t'.join(['N1_E1A',' '.join(rs),unit,'E1 thin rows held (PLAN3 E1, kit N1_E1A MAP_NO_HOME.tsv; callee ranking in the N1_E1C README): the parent unit\'s ??_G grades EQ and binds the callee destructor by its PDB-style name, but '+(why%(' '.join(cs)))+' A thin row before that would add a second spelling at the callee address (tracker step 8).']))
        assert allr==old,(sorted(allr^old))
        split+=1; continue
    out.append(l)
K6O='N1_K6O\t0x004316CF 0x004636CF 0x0047547D 0x004754C6 0x00475861 0x004758E3 0x004759AD 0x00475D07 0x00475D50 0x007203A0 0x007AE1D0 0x009AB2F0 0x009D40B0 0x00A2DC90\tK6O held rows (kit parked)\tN1_K6O parked (2026-12-16, advisor ruling): each graded leaf inlines its row-local CCharString::operator< (leaf relocations go straight to the inlined body\'s callee), so the fable_string.h body cannot replace it in one round. The 9 Compare rows (first nine) call the stand-ins ?Compare_00411570@@YIJPBD0@Z / ?Compare@@YIJPBD0@Z and wait on nf294\'s CBasicString<char>::Compare port (0x00411570). The 5 a109 rows (last five) call 0x00429950 with the header\'s test order (FableWin global_console.obj proc 588: equal false, this null true, other null false) but a fall-through block layout: an identity check of what retail inlined in those leaves (std::less or a CCompareString path). K6O lands after both; then its 212 bytes-only no-home ??MCCharString copies book one emitter per shape (63a9, bd36, 5749). 0x00519230 (map<CCharString,long>::operator[]) has a truncated // Leaf: line to complete.'
while out and out[-1]=='': out.pop()
if not any(x.startswith('N1_K6O\t0x004316CF') for x in out): out.append(K6O)
out.append('')
open(T3,'w').write('\n'.join(out))
print('struck',struck,'reworded',reworded,'split',split)
