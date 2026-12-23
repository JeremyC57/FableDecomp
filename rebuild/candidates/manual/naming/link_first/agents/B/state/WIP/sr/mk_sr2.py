# folders for the second research round: SR13 (open rows of B4/B5), SR14 (open rows of B6/B7); same tools and layout as SR1-SR12, headers from the current wt_coord
import csv,os,re,shutil,glob
S='/opt/fable_lane/'
inkit=set()
for k in glob.glob(S+'codex_review/kits/B_*/EXPECTED_MOVES.tsv'): inkit|=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(k,errors='replace').read()))
P=[r for r in csv.DictReader(open(S+'sr/ASSIGN.tsv'),delimiter='\t') if r['wave'] in('open','HELD')]
H=[]; rows={}
for f in glob.glob(S+'sr/SR[1-9]*/ROUTE_ROWS.tsv'):
    for r in csv.DictReader(open(f),delimiter='\t'):
        H=H or list(r); rows.setdefault(r['address'],[]).append((r,f.split('/')[-2]))
for k,bs in ((13,('B4','B5')),(14,('B6','B7'))):
    d=f'{S}sr/SR{k}'; os.makedirs(d+'/try',exist_ok=True); n=0
    o=open(d+'/ROUTE_ROWS.tsv','w'); q=csv.DictWriter(o,H,delimiter='\t',lineterminator='\n'); q.writeheader()
    w=open(d+'/ROWS.tsv','w'); w.write('address\tgroup\tstatus\tcurrent_self\n'); a2=open(d+'/OPEN_GROUPS.tsv','w'); a2.write('home\tgroups\tcallers\tearlier_researcher\tblockers\n')
    for r in P:
        if r['builder'] not in bs: continue
        for h in r['home_addresses'].split(','):
            if not h or h in inkit: continue
            L=rows.get(h,[]); n+=1
            for x,_ in L: q.writerow(x)
            if L: x=L[0][0]; w.write(f"{h}\t{x['group']}\t{x['status']}\t{x['current_self']}\n")
            a2.write('\t'.join([h,r['groups'],r['caller_addresses'],','.join(sorted({s for _,s in L})),r['blockers'] or ''])+'\n')
    for z in (o,w,a2): z.close()
    t=d+'/tools'; shutil.rmtree(t,ignore_errors=True); shutil.copytree(S+'sr/SR8/tools',t)
    for x in os.listdir(t):
        p=f'{t}/{x}'
        if os.path.isfile(p): s=open(p,errors='surrogateescape').read().replace('sr/SR8',f'sr/SR{k}'); open(p,'w',errors='surrogateescape').write(s)
    open(d+'/env.sh','w').write(open(S+'sr/SR8/env.sh').read().replace('SR8',f'SR{k}'))
    x=d+'/x'; os.makedirs(x+'/rebuild',exist_ok=True)
    for b in os.listdir(S+'wt_coord'):
        if b not in('rebuild','.git') and not os.path.lexists(f'{x}/{b}'): os.symlink(f'{S}wt_coord/{b}',f'{x}/{b}')
    for b in os.listdir(S+'wt_coord/rebuild'):
        if b!='include' and not os.path.lexists(f'{x}/rebuild/{b}'): os.symlink(f'{S}wt_coord/rebuild/{b}',f'{x}/rebuild/{b}')
    if not os.path.exists(x+'/rebuild/include'): shutil.copytree(S+'wt_coord/rebuild/include',x+'/rebuild/include')
    for b in ('bind.tsv','bind.tsv.self'): shutil.copy(S+'sr/SR8/'+b,d+'/'+b)
    print(k,n,'homes')
