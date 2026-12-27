import csv,subprocess,os,glob,re,collections
R=os.environ['S']+'/wt_coord'
f=glob.glob(R+'/rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ALL_FAULTY.tsv')[0]
ch=set(re.findall(r'([0-9a-f]{8})\.cpp',subprocess.run(['git','-C',R,'diff','--name-only','17bd819faf','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout))
d=p=t=0;rows=set()
for r in csv.DictReader(open(f),delimiter='\t'):
    w=re.findall(r'[0-9a-f]{8}',r['wrong_rows'].lower())
    if not w: continue
    t+=1;rows|=set(w);n=sum(x in ch for x in w)
    if n==len(w): d+=1
    elif n: p+=1
print('tables',t,'done',d,'part',p,'rows',len(rows&ch),'of',len(rows))
