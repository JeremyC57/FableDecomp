"""mkinput.py KIT STAGE OBJDIR OUT : the kit's input folder (src, tests, hdr, tables) as the pre-check (lanes/ahead) and the packer read it, from the stage and STAGE/tab. Tables that are written by hand stay (EXPECTED_ADD, LABELS, MANIFEST_RELABEL, CATALOG_EDITS, README)."""
import sys,shutil,hashlib,glob
from base import *
kit,st,od,out=sys.argv[1:5]; st+='/'; out+='/'; rows=open(st+'rows').read().split(); T=st+'tab/'; g2=open(st+'g2').read().split()
for d in('src','tests','hdr'): shutil.rmtree(out+d,ignore_errors=True); os.makedirs(out+d)
n=0
for a in rows:
    p=st+'rebuild/src/compiled/'+ent[a]['Source']; b=open(p,'rb').read(); assert b!=open(W+'rebuild/src/compiled/'+ent[a]['Source'],'rb').read(),('equal to HEAD',a); open(out+'src/%s.cpp'%a,'wb').write(b)
    q=st+'rebuild/tests/'+ent[a]['TestSource']
    if os.path.exists(q): shutil.copyfile(q,out+'tests/%s.cpp'%a); n+=1
H=sorted(glob.glob(st+'rebuild/include/**/*.h',recursive=True)); [shutil.copyfile(h,out+'hdr/'+os.path.basename(h)) for h in H]
w=lambda f,L: open(out+f,'w',encoding='latin1',newline='').write(''.join(l.rstrip('\n')+'\n' for l in L))
w('rows.txt',rows); w('HDRPATH.tsv',['%s\t%s'%(os.path.basename(h),h[len(st):]) for h in H]); w('NEW',[])
for f in('HAND.tsv','KIT.tsv','TABLE_ADD.tsv'): shutil.copyfile(T+f,out+f)
if os.path.exists(T+'TABLE_HELD.tsv'): open(out+'TABLE_ADD.tsv','a').write(open(T+'TABLE_HELD.tsv').read())      # deletes that respell_batch holds back for a row without a census entry
L=[l.replace('\tLOOK: ','\t') for l in open(T+'DESCRIPTIVE.tsv',encoding='latin1')]; HL={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}
L=[('replace'+l[3:].rstrip('\n')+' was:'+HL[l.split('\t')[1]] if l.startswith('add\t') and HL.get(l.split('\t')[1],l.split('\t')[2])!=l.split('\t')[2] else l) for l in L]      # a line that HEAD has under the old name is replaced
w('DESCRIPTIVE.tsv',L)
tp={l.split('\t')[0]:l.split('\t')[1] for l in open(od+'/tests.tsv')}; two={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(T+'MODEL_TESTS_2.tsv')}
M=['address\ttest\twhy']
for a in rows:
    if tp[a]!='PASS alone': continue
    M.append('%s\trebuild/tests/%s\t%s'%(a,ent[a]['TestSource'],two[a] if a in g2 else 'names only: the object is HEAD\'s byte for byte, only symbol names differ; the test holds its own copy of the function'))
w('MODEL_TESTS.tsv',M)
w('BASE.tsv',sorted('/%s\t%s'%(p,hashlib.sha1(open(W+p,'rb').read() if os.path.exists(W+p) else b'').hexdigest()) for p in ['rebuild/src/compiled/'+ent[a]['Source'] for a in rows]+[h[len(st):] for h in H]))
w('STATE.txt',['PREPARED, NOT BUILT. Base of the texts: '+os.popen('git -C %s rev-parse HEAD'%W).read().strip()])
print('src',len(rows),'tests',n,'hdr',len(H),'MODEL_TESTS lines',len(M)-1,'of these grade 2',sum(a in g2 and tp[a]=='PASS alone' for a in rows))
