# B's 586 names of SPLIT_2026-12-22 -> what is already covered by our plan, kits or sheets, and the rest grouped for readers
import csv,re,glob,collections
W='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/'; S='/opt/fable_lane/'
R=[r for r in csv.DictReader(open(W+'SPLIT_2026-12-22.tsv'),delimiter='\t') if r['lane']=='B']; T=set(open(W+'agents/B/STRONG_LIST.tsv').read().split())
kit=set()
for f in glob.glob(S+'codex_review/kits/B_*/EXPECTED_MOVES.tsv')+glob.glob(S+'p9_b[4-7]/*/KIT.tsv')+glob.glob(S+'sr/SR1[3-8]/HOMES.tsv')+glob.glob(S+'sr/SR13/LOCATIONS.tsv'): kit|=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(f,errors='replace').read()))
print(len(R),'on STRONG_LIST',sum(r['address'] in T for r in R),'touched by our kits or sheets',sum(r['address'] in kit for r in R))
print(collections.Counter((r['bucket'],r['method']) for r in R).most_common(12))
for f in ('research/WRONG_COPY_2026-12-22.tsv',):
    q=open(W+f,errors='replace').read().split('\n'); print(f,len(q)); print('\n'.join(l[:260] for l in q[:4]))
