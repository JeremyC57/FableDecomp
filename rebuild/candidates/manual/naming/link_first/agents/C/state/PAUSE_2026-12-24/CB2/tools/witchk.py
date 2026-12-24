"""witchk.py : lines of the hash-keyed oracles (datum_witnesses, einit_anchors, einit_thunks) whose row, or a file it includes, differs in the trial tree from HEAD: hash at HEAD, hash now"""
import subprocess,re,hashlib,os,glob
os.chdir(os.environ['L']+'/t'); INC=re.compile(r'#[ \t]*include[ \t]+"\.\./src/compiled/([^"]+)"')
ch=set(x for x in subprocess.run(['git','diff','--name-only','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if os.path.exists(x))
files={re.search(r'_([0-9a-f]{8})\.cpp$',f).group(1):f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
rd=lambda f:open(f,'rb').read() if os.path.exists(f) and f in ch else subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout
def walk(f,seen,acc):
    if f in seen: return
    seen.append(f); b=rd(f); acc.update(b)
    for i in INC.findall(re.sub(r'//[^\n]*','',b.decode('utf-8','replace'))): walk('rebuild/src/compiled/'+i,seen,acc)
need={}
for o in ('datum_witnesses','einit_anchors','einit_thunks'):
    for l in subprocess.run(['git','show','HEAD:rebuild/oracles/%s.tsv'%o],capture_output=True,text=True).stdout.split('\n')[1:]:
        q=l.split('\t'); a=q[0].lower().replace('0x','').zfill(8)
        if a in files: need.setdefault(a,[]).append((o,l))
for a,L in need.items():
    s=[]; h=hashlib.sha1(); walk(files[a],s,h)
    if any(f in ch for f in s): 
        for o,l in L: print(a,o,h.hexdigest(),'| HEAD',l[:150],'| changed:',[f[-12:-4] for f in s if f in ch])
