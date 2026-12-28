import re,os,hashlib,pickle,collections
S=os.environ['S'];WT=S+'/wt_coord';C=S+'/census/cache/'
AN=re.compile(r'\?A0x[0-9a-f]{8}')
ps=open(WT+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
rows={};miss=[];nos=[]
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    kv.update(re.findall(r"\b(Source) = '([^']*)'",b))
    if 'Address' not in kv or 'Source' not in kv: nos.append(kv.get('Address','?')+' '+b[:200].replace(chr(10),' '));continue
    a=kv['Address'].lower().replace('0x','')
    h=hashlib.sha1(open(WT+'/rebuild/src/compiled/'+kv['Source'],'rb').read()).hexdigest()
    try: L=open(C+a+'.'+h+'.tsv').read().splitlines()
    except OSError: miss.append(a);continue
    f=(L[0].split('\t')+['']*5)[:5]
    rows[a]=dict(cat=kv,st=f[1],kind=f[2],note=f[3],self=f[4],refs=[tuple(l.split('\t')[:2]) for l in L[1:] if '\t' in l])
pickle.dump(rows,open(S+'/tmp1/na/rows.pkl','wb'))
print(len(rows),'missing',len(miss),collections.Counter(r['st'] for r in rows.values()),collections.Counter(r['kind'] for r in rows.values()))
print('self empty',sum(not r['self'] for r in rows.values()),'notes',collections.Counter(re.sub(r'[0-9a-fx]{6,}','#',r['note'])[:40] for r in rows.values()).most_common(8))
print(rows['004b2510']['cat'])
print('no source field',len(nos),nos[:3])
