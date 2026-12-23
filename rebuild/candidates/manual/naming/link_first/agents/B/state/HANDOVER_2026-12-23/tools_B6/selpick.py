"""selpick.py N_DIR H_DIR : names a row's object defined strongly at HEAD (h) and emits pick-any now (n), selves included; each one opens other objects' copies (gate 6b, selection change)"""
import sys,os,subprocess,glob
def sel(o):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; S={};sec={};n=None
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): n=l[6:]
        elif l.startswith('Section: '): cur=l.split('(')[-1].rstrip(')'); 
        elif l.startswith('StorageClass: '): sc=l; S.setdefault(n,(cur,sc))
        elif l.startswith('Selection: '): sec[cur]=l
    return {n:('any' if 'Any' in sec.get(c,'') else 'strong') for n,(c,sc) in S.items() if 'External' in sc and not c.startswith('0') and int(c,0)>0 and n[0]!='.'} if S else {}
for f in sorted(glob.glob(sys.argv[1]+'/*.obj')):
    a=os.path.basename(f)[:8]; h=sel(sys.argv[2]+'/'+a+'.obj'); n=sel(f)
    for s in sorted(h):
        if h[s]=='strong' and n.get(s)=='any' : print(a,s)
        elif h[s]=='strong' and s not in n: print(a,'GONE',s)
