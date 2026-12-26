"""ctorpp.py KIT.. : for every constructor row with both PDB flags 'compgen' (tmp/ctorform.tsv): is the constructor declared in the text that the compiler sees? The row's text (a thin row: its parent's) goes through
the preprocessor with the kit's headers first. Prints KIT ROW CLASS declared-line or IMPLICIT."""
import sys,re,os,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; G=S+'wt_cb2_g/rebuild/'
ST=L+'tmp/ppstub'; os.makedirs(ST,exist_ok=True)
def text(K,a,depth=0):
    f=L+'r/%s/e/%s.cpp'%(K,a)
    if not os.path.exists(f):
        q=glob.glob(G+'src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); f=q[0] if q else None
    t=open(f,errors='replace').read()
    def sub(m): return text(K,m[1],depth+1)
    return re.sub(r'(?m)^#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp".*$',sub,t) if depth<4 else t
for l in open(L+'tmp/ctorform.tsv'):
    q=l.rstrip('\n').split('\t'); K,a,c=q[:3]
    if K not in sys.argv[1:] or a=='-' or not ('compgen' in q[3] and 'compgen' in q[4]): continue
    s=c.split('::')[-1]; t=text(K,a)
    for _ in range(60):   # system headers are empty stand-ins: only class texts are read
        r=subprocess.run(['cpp','-x','c++','-w','-undef','-nostdinc','-D_MSC_VER=1310','-D_M_IX86=600','-DWIN32','-I',L+'r/%s/inc'%K,'-I',G+'include','-I',G+'include/stlport','-I',ST,'-'],input=t.encode('utf-8','replace'),capture_output=True)
        z=re.search(r'fatal error: (\S+): No such file',r.stderr.decode('utf-8','replace'))
        if not z: break
        os.makedirs(os.path.dirname(ST+'/'+z[1]),exist_ok=True); open(ST+'/'+z[1],'w').close()
    o=r.stdout.decode('utf-8','replace'); m=re.search(r'\bclass\s+(?:\w+\s+)?%s\b[^;{]*\{'%re.escape(s),o) or re.search(r'\bstruct\s+%s\b[^;{]*\{'%re.escape(s),o)
    if not m: print(K,a,c,'CLASS NOT FOUND',r.stderr.decode()[:150].replace('\n',' ')); continue
    i=m.end(); d=1
    while d and i<len(o): d+=(o[i]=='{')-(o[i]=='}'); i+=1
    b=o[m.end():i]; x=re.search(r'(?<![~\w])%s\s*\([^)]*\)\s*(?:;|\{[^}]*\}|:[^{;]*\{[^}]*\})'%re.escape(s),b)
    print(K,a,c,'DECLARED '+re.sub(r'\s+',' ',x[0])[:90] if x else 'IMPLICIT')
