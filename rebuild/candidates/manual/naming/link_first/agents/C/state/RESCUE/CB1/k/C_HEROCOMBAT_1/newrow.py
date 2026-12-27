# newrow.py: adds the two new thin rows 0x00453687 and 0x004536A4 to the built kit C_HEROCOMBAT_1 (called by after_finish.sh; adds each line once)
import os,hashlib,subprocess
L=os.environ['L']; K='C_HEROCOMBAT_1'; KD=os.environ['KITS']+'/'+K; D=L+'/v12/hs/'
def rd(f): return open(KD+'/'+f).read() if os.path.exists(KD+'/'+f) else ''
def add(f,line,hdr=''):
    t=rd(f) or (hdr+'\n' if hdr else '')
    if line in t.split('\n'): return
    open(KD+'/'+f,'w').write((t if not t or t.endswith('\n') else t+'\n')+line+'\n')
def drop(f,pre):
    t=rd(f).split('\n'); open(KD+'/'+f,'w').write('\n'.join(l for l in t if not l.startswith(pre)))
BIND=subprocess.run(['git','-C',os.environ['W'],'show','origin/FullDecomp-C:rebuild/oracles/reloc_bindings.tsv'],capture_output=True,text=True,check=True).stdout.split('\n')
def bound(sym,a): return any(l.split('\t')[:2]==[sym,a] for l in BIND)
for a,cls,byt,to in (('00453687','CHeroAbilityStatWeight','e918e1ffff','0x004517A4'),('004536a4','CHeroAbilityStatPackage','e9bae0ffff','0x00451763')):
    sym='??1%s@@QAE@XZ'%cls; b='00/45/%s_%s_%s'%(cls,cls,a); S='rebuild/src/compiled/'+b+'.cpp'; T='rebuild/tests/'+b+'_test.cpp'
    for p,src,k in((S,D+'src/'+a+'.cpp','new row source'),(T,D+'test_new/'+a+'.cpp','new row test')):
        x=open(src).read(); d=KD+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w').write(x); drop('FILES.tsv',p+'\t')
        add('FILES.tsv','\t'.join([p,hashlib.sha1(x.encode()).hexdigest(),str(x.count('\n')),'stage/'+p,k,'']))
    why='%s: jmp %s (the destructor of the map that is the only member of %s); beside its constructor'%(K,to,cls)
    add('NEW_ROWS.tsv','\t'.join([a,cls,'~'+cls,'5',byt,b+'.cpp',b+'_test.cpp',a+'_TEST PASS','','','add']),'\t'.join('address module name length bytes source test pass flags compiler manifest'.split()))
    add('BOUNDS.tsv','\t'.join([a,'5','%s::~%s'%(cls,cls),why]),'start\tlength\tname\tevidence')
    add('ROWS.txt',a); add('rows.txt',a); add('SELF_SYMBOLS.tsv','\t'.join([a,sym,'RELOCATION_MATCH',sym])); add('OPTION_S.tsv',a+'\t00458aa7','thin\tparent')
    add('LABELS.tsv','\t'.join([a,'%s::~%s'%(cls,cls),'Name: FableWin.pdb and Ego_d.pdb; 5 bytes, jmp %s'%to]),'address\tname\tevidence')
    # a name that reloc_bindings.tsv has at HEAD needs no table line and is no move (0x004536A4: witness 0x00458B9D)
    if not bound(sym,a):
        add('TABLE_CHANGES.tsv','\t'.join(['add',sym,a,a,K+': the address of the destructor, by the new row']),'action\tsymbol\ttarget\twitness\tnote')
        add('EXPECTED_MOVES.tsv',a+'\t-\tagree_pdb','address\tfrom\tto')
print('new rows added 2')
