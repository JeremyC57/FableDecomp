import pickle,os,collections,json,re,sys
S='/tmp/claude-0/s/912842151751/scratchpad';W=S+'/wt_coord';WS=S+'/tmp1/ws';IT=pickle.load(open(WS+'/items.pkl','rb'));NB=int(sys.argv[1])
sys.path.insert(0,W+'/tools/decomp_pipeline');import naming_status as NS;sets=NS.pdb_sets()
def cost(i): return 3+sum(1.5+len(d['loc']) for d in i['used'].values())
fn=sorted(t for t in IT if int(t,16)<0x0122d000);da=sorted(t for t in IT if int(t,16)>=0x0122d000)
tot=sum(map(lambda t:cost(IT[t]),IT));lim=tot/NB
B=[];cur=[];c=0
for t in fn+da:
    if cur and c>=lim*0.98 : B.append(cur);cur=[];c=0
    cur.append(t);c+=cost(IT[t])
B.append(cur);sz=[]
for n,b in enumerate(B,1):
    o=[]
    for t in b:
        i=IT[t];o.append('### %s [%s]%s%s'%(t,'+'.join(sorted(i['why'])),'  KIT '+','.join(i['kit']) if i['kit'] else '','' ))
        o.append('HOME (%s) %s'%(i['home_ev'],i['home'] or '-')+(('  | '+i['home_src']) if i['home_src'] else '')+('  | rows that use this name: %d'%i.get('right_users',0)))
        for s,d in i['used'].items():
            o.append('USED (%s%s) %s'%(d['ev'],', class table slot' if d['table'] else '',s)+('  KIT '+','.join(d['kits']) if d['kits'] else '')+('  OTHER ACCOUNT '+'; '.join(k for k,v in d['others']) if d['others'] else ''))
            for k,v in d['loc'][:12]:
                rows=','.join(a for a,_ in v[:12])+(' +%d more'%(len(v)-12) if len(v)>12 else '')
                own=v[0][1]
                o.append('  rows '+rows+' :: '+(' ;; '.join('%s:%d `%s`'%('OWN' if f==own else f,ln,x) for f,ln,x in k[:3]) or 'NO PLACE FOUND')+(' [OWN=%s]'%own if len(v)==1 or any(f==own for f,_,_ in k) else ''))
            if len(d['loc'])>12: o.append('  +%d more places: python3 %s/show.py %s'%(len(d['loc'])-12,WS,t))
        if i['pdb']: o.append('PDB same class and name: '+' ;; '.join('%s {%s}'%(x,','.join(sorted(sets.get(x,())))) for x in i['pdb'][:5]))
    x='\n'.join(o)+'\n';open(WS+'/in/B%02d.txt'%n,'w').write(x);open(WS+'/in/B%02d.list'%n,'w').write('\n'.join(b)+'\n');sz.append((n,len(b),len(x)//1000,b[0],b[-1]))
print(len(B),sz)
