"""leafpre.py KNN KIT : gate step 4 (LANDVERIFY_STRICT_LEAF) before the gate: the `// Leaf:` line of every staged row source must be an exact symbol of the row's object
(a short leaf of HEAD passes only the lax grade); rows whose object is missing are listed"""
import sys,os,re,subprocess
k,kit=sys.argv[1:3]; B='/opt/fable_lane/p9_b6/'; bad=n=0; miss=[]
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
for r,_,fs in os.walk(os.path.join(kit,'stage/rebuild/src/compiled')):
    for f in sorted(fs):
        a=f[-12:-4]; m=re.search(r'^// Leaf: (\S.*?)\s*$',open(os.path.join(r,f),errors='replace').read(),re.M)
        if not m: print(a,'no Leaf line'); bad+=1; continue
        o=f'{B}{k}/out/_work/obj/{a}.new.obj'; n+=1
        if not os.path.exists(o): miss.append(a); s=None
        else: s={A(l.split()[-1]) for l in subprocess.run(['objdump','-t',o],capture_output=True,text=True).stdout.split('\n') if l.startswith('[')}
        ok=(A(m[1]) in s) if s is not None else m[1][:1] in '?_@$'
        if not ok: print(a,'BAD leaf',m[1][:120]); bad+=1
print('leafpre',n,'rows,',len(miss),'without an object (form only)',' '.join(miss),',',bad,'bad'); sys.exit(1 if bad else 0)
