"""pick.py KIT LIMIT : the next script groups in the order of their lowest address, whole groups, up to LIMIT rows (thin rows and units); writes w/UN/<KIT>.pick.tsv and .rows.
Left out: units in w/UN/done_units, groups with a row that somebody has claimed (COORDINATION_CLAIMS.tsv, status claimed, not C_UNIT_*) or that stands in a kit folder of ED7; each is printed"""
import sys,os,re,glob,csv; KIT,N=sys.argv[1],int(sys.argv[2]); W=os.environ['W']; S=os.environ['S']
done=set(open('w/UN/done_units').read().split()); L=[l.rstrip('\n').split('\t') for l in open('w/UN/VERDICT.tsv')][1:]
G=[l for l in L if l[0]=='ok' and 'register_scripts.obj' in l[4] and l[2] not in done]; G.sort(key=lambda l:min([l[2]]+l[3].split()))
CL={}
for l in open(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',encoding='utf-8',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)>5 and f[4].startswith('claimed') and not f[5].startswith('C_UNIT_') and f[0]>='2027':      # older claims of these rows are of landed or given-up kits of 23 to 28 December; main claimed the pilot over them
        for a in re.findall(r'\b00[0-9a-f]{6}\b',f[2].lower().replace('0x','')): CL.setdefault(a,[]).append((f[0],f[1],f[5][:60]))
ED={}
for p in glob.glob(S+'/lanes/ED7/kit_C_NAMES2_*/MODEL.tsv')+glob.glob(S+'/codex_review/kits/C_NAMES2_*/rows.txt'):
    for l in open(p,encoding='utf-8',errors='replace'):
        for a in re.findall(r'^(?:0x)?(00[0-9a-f]{6})\b',l.lower()): ED.setdefault(a,p[len(S)+1:])
pick=[]; n=0; seen=set()
for l in G:
    U=[l[2]]+l[3].split(); c=[(a,CL[a]) for a in U if a in CL]; e=[(a,ED[a]) for a in U if a in ED]
    if e or c: print('LEFT OUT',l[2],'claimed' if c else '',c[:2],e[:2]); continue
    if set(U)&seen: print('LEFT OUT',l[2],'a row stands in another group:',sorted(set(U)&seen)); continue
    if n+len(U)>N: break
    pick.append(l); n+=len(U); seen|=set(U)
open('w/UN/%s.pick.tsv'%KIT,'w').write(''.join('%s\t%s\t%s\t%s\n'%(l[2],l[3],l[4],l[5]) for l in pick)); open('w/UN/%s.rows'%KIT,'w').write('\n'.join(a for l in pick for a in [l[2]]+l[3].split())+'\n')
print(KIT,len(pick),'groups',n,'rows, thin',sum(len(l[3].split()) for l in pick),'from',min(seen),'to the group of',min([pick[-1][2]]+pick[-1][3].split()),'; highest row',max(seen))
