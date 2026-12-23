"""mkin.py KEEPFOLDER KIT FAMILY : KIT.tsv and the self lines of HAND.tsv from rows.txt: old = the leaf function of HEAD's object ($L/head/ADDR.obj, made by headobj.sh), new = the // Leaf: line of the edited tree. Extra callee pairs: callees.tsv (owner old new target)."""
import sys,os,glob,re,subprocess
d,k,fam=sys.argv[1:]; L=os.environ['L']; rows=open(d+'/rows.txt').read().split(); SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace')}; K=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; H=['owner\told\tnew\ttarget']
for a in rows:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; new=re.search(r'// Leaf: ([?_@]\S+)',open(f,errors='replace').read())[1]
    nm=[l.split()[-1] for l in subprocess.run(['llvm-nm','--defined-only',L+'/head/%s.obj'%a],capture_output=True,text=True).stdout.splitlines() if ' T ' in l]
    old=[x for x in nm if not x.startswith(('??_G','??_E','??0CIteratorTag'))] or nm[:1]; assert len(old)==1,(a,nm)
    K.append('\t'.join((a,fam,'self','self','hand_port',new,a,'')))
    if SS.get(a) in nm: continue   # prep's own line has the self pair; a second HAND line for the row pushes it out (E1_SHARED_1, 2026-12-23)
    if old[0]!=new: H.append('\t'.join((a,old[0],new,a)))
if os.path.exists(d+'/callees.tsv'): H+=[l for l in open(d+'/callees.tsv').read().split('\n') if l]
open(d+'/%s.tsv'%k,'w').write('\n'.join(K)+'\n'); open(d+'/HAND.tsv','w').write('\n'.join(H)+'\n'); print(len(K)-1,'rows,',len(H)-1,'hand lines')
