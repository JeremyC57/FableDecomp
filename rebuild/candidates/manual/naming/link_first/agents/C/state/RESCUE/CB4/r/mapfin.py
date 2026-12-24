import re,glob,os,subprocess,pickle,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'
own={}
for q in ['map1','map2','map3','map4','map5','map6']:
    p=L+'r/'+q+'.q.log'
    if os.path.exists(p):
        for l in open(p):
            m=re.match(r"([0-9a-f]{8}) (SAME|DIFF)\S* \['(.*?)'",l)
            if m: own[m[1]]=(m[2],m[3])
K={}
for k in('C_MAPCTOR_1','C_MAPCTOR_2'):
    r=[]
    for f in sorted(glob.glob(L+'in/'+k+'/src/*.cpp')):
        a=os.path.basename(f)[:8]; r.append(a); K[a]=k; t=open(f).read()
        if '// Leaf: LEAF' in t:
            if a not in own: print('no name for',a); continue
            open(f,'w').write(t.replace('// Leaf: LEAF','// Leaf: '+own[a][1]))
        elif a in own:
            m=re.search(r'^// Leaf: (\S+)',t,re.M)
            if m and m[1]!=own[a][1]: print('leaf',a,m[1][:90],'|',own[a][1][:90])
        elif a not in own: print('not in a q log',a)
    open(L+'in/'+k+'/rows.txt','w').write('\n'.join(r)+'\n'); print(k,len(r))
P=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
bad=[a for a,(s,n) in own.items() if s!='SAME' and a in K]; print('not same',bad)
new={a:own[a][1] for a in K if a in own}
for c,v in P.items():
    if c.endswith('#self') or c in K: continue
    for n,t in v:
        if t in new and n!=new[t]: print('caller outside',c,'->',t,n[:90],'| should',new[t][:110])
