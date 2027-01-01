import sys,glob,os,collections,re,subprocess
P=sys.argv[1]; T=collections.defaultdict(list)
used={(l.split('\t')[0],l.split('\t')[1]):l.split('\t')[3] for l in open(os.environ['L']+'/nc/used_final.tsv').read().splitlines()[1:]}
for f in sorted(glob.glob(P+'/pk_????????.tsv')):
    a=f[-12:-4]
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0] in('NEQ','NEQ_AMBIG'): T[(q[2],q[-1],q[5],q[6],'used' if 'y' in q[7:9] else 'no')].append(a)
und=lambda s: subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.split('\n')[1].strip()
n=0
for k,v in sorted(T.items(),key=lambda x:(x[0][4]!='used',x[0][0])):
    n+=len(v); print('| 0x%s | `%s` | %s | %s | %s | %s |'%(k[0].upper(),re.sub(r'(public|private|protected): |__thiscall |class |struct |virtual ','',und(k[1]))[:120],k[2],k[3],k[4],' '.join('0x'+x.upper() for x in v)))
print('copies',n,'used',sum(len(v) for k,v in T.items() if k[4]=='used'),'rows with a used one',len({x for k,v in T.items() if k[4]=='used' for x in v}))
