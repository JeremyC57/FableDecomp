# w2.py : wave 2 rows of B7: copy the research recipe of each row into p9_b7/w2 (current FullDecomp + header kit stage), apply the header kit's "Recipe changes", grade it. Writes w2_rows.tsv
import csv,glob,os,re,subprocess,sys,shutil
S='/opt/fable_lane/'; T=S+'p9_b7/w2/'; O=S+'p9_b7/w2_out/'; os.makedirs(O,exist_ok=True); LT=os.environ['LT']; P={p[-12:-4]:p for p in glob.glob(T+'rebuild/src/compiled/*/*/*.cpp')}
RC={}
for l in open(S+'codex_review/kits/B_STRONG_HDR_1/README.md').read().split('## Recipe changes')[1].split('\n## ')[0].splitlines():
    m=re.match(r'\| 0x([0-9A-F]{8}) \| (.*) \|$',l)
    if m: RC[m[1].lower()]=m[2]
only=set(sys.argv[1:]); out=[]
for q in csv.reader(open(S+'sr/ASSIGN.tsv'),delimiter='\t'):
    if q[0]!='B7' or q[1]!='2': continue
    homes=[x for x in q[6].split(',') if x]; callers=[x for x in q[7].split(',') if x]
    for a in homes+callers:
        if only and a not in only: continue
        kind='home' if a in homes else 'caller'; r=[p for sr in dict.fromkeys(re.findall(r'SR\d+',q[3])) for p in (glob.glob(S+'sr/%s/recipes/homes/*%s.cpp'%(sr,a))+glob.glob(S+'sr/%s/recipes/*%s.cpp'%(sr,a)))]
        if not r: out.append((q[3],a,kind,q[2],'NO_FILE','','')); continue
        t=open(r[0],encoding='utf-8',errors='replace',newline='').read(); note=RC.get(a,'')
        for x,y in re.findall(r'(FABLE_RETAIL_\w+) -> (?:existing )?(\w+)',note):
            if y.startswith('_'): y=x[:x.rindex('_GETPLAYER')]+y
            t=t.replace(x,y)
        for x in re.findall(r'drop (FABLE_RETAIL_\w+)',note): t=re.sub(r'^#define %s\b.*\n'%x,'',t,flags=re.M)
        for x in re.findall(r'add (?:existing )?(FABLE_RETAIL_\w+)',note): t='#define %s\n'%x+t if '#define '+x not in t else t
        base=S+'p9_b7/w2_head/'+a+'.cpp'; os.makedirs(os.path.dirname(base),exist_ok=True)
        if not os.path.exists(base): shutil.copy(P[a],base)
        os.path.exists(P[a]) and os.unlink(P[a]); open(P[a],'w',encoding='utf-8',newline='').write(t)
        fl=(re.search(r'^//\s*Flags:\s*(.*)$',t,re.M) or [0,''])[1].split('\r')[0].split(); d=O+a; os.makedirs(d,exist_ok=True)
        fl=[f for f in fl if f.startswith('/')]
        try: x=subprocess.run(['timeout','-k','5','120','nice','-n','10','python3','-I','-B',LT_:=T+'tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py',P[a],a,d]+fl,capture_output=True,text=True,cwd=T,env=dict(os.environ,FABLE_ROOT=T.rstrip('/')))
        except Exception as e: x=None
        s=(x.stdout+x.stderr) if x else ''; open(d+'/out','w').write(s)
        g=(re.search(r'^grade (\S+)',s,re.M) or [0,'FAIL'])[1]; er=(re.search(r'.*error.*',s) or [''])[0][-150:] if g=='FAIL' else ''
        neq=[l.split()[-1] for l in s.splitlines() if re.match(r'\s*NEQ',l)]
        out.append((q[3],a,kind,q[2],g,str(len(neq)),note+(' | '+er if er else '')))
open(S+'p9_b7/w2_rows.tsv' if not only else S+'p9_b7/w2_rows_part.tsv','w').write(''.join('\t'.join(o)+'\n' for o in out)); print(len(out))
