"""apply_ptr.py ROW... : apply C6's opt-in patches to the worktree with a comment that names the homes (EDITS evidence)"""
import os,re,sys,subprocess
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.path.dirname(os.path.abspath(__file__))]
import flagline,census_pairs
L=os.environ['L'];W=os.environ['W'];P=os.environ['PL']+'/C6'
E={}
for l in open(L+'/ptr/edits.tsv'):
    q=l.rstrip('\n').split('\t'); a=q[2].rsplit('_',1)[1][:8]; E.setdefault(a,[]).append(q)
def T(sym):
    m=re.match(r'\?\w+@\?\$C(?:IV)?CountedPointer@(\$\$CB)?[UV]((?:\w+@)+)@@@',sym)
    return ('const ' if m.group(1) else '')+'::'.join(reversed(m.group(2).strip('@').split('@')))
def edit(a):
    q=E[a][0]; p=W+'/'+q[2]
    subprocess.run(['git','checkout','-q','--',q[2]],cwd=W,check=True)
    head=open(p,'rb').read()
    r=subprocess.run(['patch','-p1','-s','--binary','-i','%s/diffs/%s.diff'%(P,a)],cwd=W,capture_output=True,text=True)
    if r.returncode: # line endings
        sys.exit(a+' '+r.stdout)
    new=open(p,'rb').read(); nl=b'\r\n' if b'\r\n' in head else b'\n'
    H=head.split(b'\n'); out=[]; i=0
    for x in new.split(b'\n'):
        if i<len(H) and x==H[i]: out.append(x); i+=1; continue
        s=x.decode('latin1').rstrip('\r')
        if s.startswith('class ') and 'template<>' in s: continue   # STL_SPECDECL line: another group
        m=re.fullmatch(r'#define (\w+)',s); assert m,(a,s)
        mac=m.group(1)
        ev=[(T(z[6].split(' : ')[0]),z[5][2:].upper()) for z in E[a] if z[0]=='M:'+mac and 'ountedPointer@' in z[6]]
        ev=['%s 0x%s'%e for e in ev]
        if mac.endswith('DELETEDATA_DECL_ONLY'): c='the deleter is the landed row (%s): only declared here'%', '.join(ev)
        elif mac.endswith('RELEASEDATA'): c='the release copy equals the landed row (%s)'%', '.join(ev)
        else: c='the Reset copy equals the landed row (%s)'%', '.join(ev)
        out.append(('#define %s   // %s'%(mac,c)).encode()+(b'\r' if nl==b'\r\n' else b''))
    assert i==len(H),(a,i,len(H))
    open(p,'wb').write(b'\n'.join(out))
if __name__=='__main__':
    ent=census_pairs.catalog(W)
    for a in (sys.argv[1:] or sorted(E)):
        edit(a); o=flagline.fix(W+'/rebuild/src/compiled/'+ent[a]['Source'],ent[a].get('CompilerFlags',''))
        if o is not None: print('flags line',a,o,'->',ent[a].get('CompilerFlags','') or '(none)')
