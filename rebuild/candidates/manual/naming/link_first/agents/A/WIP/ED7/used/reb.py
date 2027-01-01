"""reb.py KIT STAGEOUT ROW:cN.. : three-way merge of a draft of account C on today's source (base = the row's source at 43422759f4); tells conflicts and switches that no shared header knows"""
import os,sys,subprocess,glob,re
W=os.environ['W'].rstrip('/')+'/'; U=os.environ['L']+'/w/used/'; kit,out=sys.argv[1:3]
inc=subprocess.run("grep -rhoE 'FABLE_[A-Za-z0-9_]+' rebuild/include",shell=True,cwd=W,capture_output=True,text=True).stdout.split(); inc=set(inc)
for q in sys.argv[3:]:
    a,c=q.split(':'); d=glob.glob(U+kit+'/'+c+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; rel=d[d.index('rebuild/src'):]
    bases=subprocess.run(['git','log','--format=%h','-12','--',rel],cwd=W,capture_output=True,text=True).stdout.split()
    b=subprocess.run(['git','show','43422759f4:'+rel],cwd=W,capture_output=True,text=True)
    cur=open(W+rel).read(); dr=open(d).read(); base=b.stdout if not b.returncode else None; note=''
    if base is None: print(a,'NO BASE',rel); continue
    o=U+kit+'/'+out+'/'+rel; os.makedirs(os.path.dirname(o),exist_ok=True)
    T=U+kit+'/_m'; os.makedirs(T,exist_ok=True)
    for n,t in(('cur',cur),('base',base),('dr',dr)): open(T+'/'+n,'w').write(t)
    r=subprocess.run(['git','merge-file','-p',T+'/cur',T+'/base',T+'/dr'],capture_output=True,text=True); open(o,'w').write(r.stdout)
    import difflib
    add=[l[1:] for l in difflib.ndiff(cur.splitlines(),r.stdout.splitlines()) if l[0]=='+']
    sw=set(re.findall(r'#\s*define\s+(FABLE_\w+)','\n'.join(add)))
    print(a,'conflicts',r.returncode,'base==cur',base==cur,'unknown switches',sorted(sw-inc),'dropped words',[w for w in('volatile','__asm','naked','novtable','wchar_t') if any(w in l for l in add)])
