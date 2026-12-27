# newrow.py: adds the new thin row 0x004E1B46 to the built kit C_CTCLIST_1 (called by after_finish.sh; adds each line once). Written again after the restart of 2026-12-27
import os,sys,hashlib
L=os.environ['L']; K='C_CTCLIST_1'; KD=os.environ['KITS']+'/'+K; D=L+'/v12/ct/'; a='004e1b46'
sys.path.insert(0,L+'/t'); import lib
def rd(f): return open(KD+'/'+f).read() if os.path.exists(KD+'/'+f) else ''
def add(f,line,hdr=''):
    t=rd(f) or (hdr+'\n' if hdr else '')
    if line in t.split('\n'): return
    open(KD+'/'+f,'w').write((t if not t or t.endswith('\n') else t+'\n')+line+'\n')
def drop(f,pre):
    t=rd(f).split('\n'); open(KD+'/'+f,'w').write('\n'.join(l for l in t if not l.startswith(pre)))

byt=lib.rd(0x4e1b46,18).hex(); assert byt.startswith('56') and byt.endswith('c20400'),byt
V='pair@V?$CIntelligentPointer@VCThing@@@@J@std@@'; AL='V?$allocator@U?$'+V+'@2@'
sym='??0?$list@U?$'+V+'V?$allocator@U?$'+V+'@2@@std@@QAE@ABV?$allocator@U?$'+V+'@1@@Z'
assert sym==open(L+'/k/'+K+'/new6b.tsv').read().split('\n')[0].split('\t')[2],sym
mod='std::list<std::pair<CIntelligentPointer<CThing>,long> >'; b='00/4e/stdlistpairCIntelligentPointerCThinglong_list_'+a; S='rebuild/src/compiled/'+b+'.cpp'; T='rebuild/tests/'+b+'_test.cpp'
for p,src,k in((S,D+'src/'+a+'.cpp','new row source'),(T,D+'test_new/'+a+'.cpp','new row test')):
    x=open(src).read(); d=KD+'/stage/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w').write(x); drop('FILES.tsv',p+'\t')
    add('FILES.tsv','\t'.join([p,hashlib.sha1(x.encode()).hexdigest(),str(x.count('\n')),'stage/'+p,k,'']))
why=K+': the one caller CTCDExplosiveTrail::CTCDExplosiveTrail 0x004E3401 constructs its list ComponentTraps with it; it calls the list base constructor 0x004DB72D and ends with ret 4'
add('NEW_ROWS.tsv','\t'.join([a,mod,'list','18',byt,b+'.cpp',b+'_test.cpp',a+'_TEST PASS','','','add']),'\t'.join('address module name length bytes source test pass flags compiler manifest'.split()))
add('BOUNDS.tsv','\t'.join([a,'18',mod+'::list',why]),'start\tlength\tname\tevidence')
add('ROWS.txt',a); add('rows.txt',a); add('SELF_SYMBOLS.tsv','\t'.join([a,sym,'RELOCATION_MATCH',sym])); add('OPTION_S.tsv',a+'\t004e3401','thin\tparent')
add('LABELS.tsv','\t'.join([a,mod+'::list','FableWin.pdb and Ego_d.pdb list the constructor of this list (there without an argument); 18 bytes, calls the list base 0x004DB72D']),'address\tname\tevidence')
add('TABLE_CHANGES.tsv','\t'.join(['add',sym,a,a,K+': the address of the constructor, by the new row']),'action\tsymbol\ttarget\twitness\tnote')
print('new rows added 1')
