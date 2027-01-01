"""mkkit.py : inputs of C_USED_3B (kit_C_USED_3B/) from the stage w/USED3B"""
import os,glob,subprocess,shutil
S=os.environ['S']; W=S+'/wt_ed2/'; st='w/USED3B/'; D=S+'/lanes/ED2/kit_C_USED_3B/'; shutil.rmtree(D,ignore_errors=True); os.makedirs(D+'extra'); N='; no name of the row changes'
M={'00cab370':'the class comes from engine/CBasePin.h; ~CUnknown 0x00CA7780 calls ~CMyBaseObject 0x00CACAF0, as in Fable.exe'+N,'00cac070':'the class comes from engine/CBasePin.h; ~CUnknown 0x00CA7780 calls ~CMyBaseObject 0x00CACAF0, as in Fable.exe'+N,
 '009b7b10':'the vector is STLport\'s from the shared header: _M_range_insert 0x009B54E0, reserve 0x009B4EB0 and DeallocateMemory 0x009B5FB0 are equal to their homes'+N}
assert set(M)==set(open(st+'rows').read().split())
open(D+'C_USED_3B.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); open(D+'HAND.tsv','w').close(); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%x for x in sorted(M.items())))
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(); P=[]
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    if not os.path.isfile(p): continue
    q=p[len(st):]; assert os.path.exists(W+q),q
    if open(W+q,'rb').read()!=open(p,'rb').read(): r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; P.append(r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode())); print(q)
open(D+'edits.patch','wb').write(b''.join(P)); print('files',len(P))
