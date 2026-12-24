"""edit.py ROOT : RS5's patches for the link-only names, deleting and own destructors; comments of HEAD stay as they are (RS5 renamed inside them too), a // Name: line says where the name comes from"""
import csv,os,re,subprocess,sys,glob,difflib
S=os.environ['S']; K=os.environ['KEEP']+'/LINK_1/'; root=sys.argv[1]; csv.field_size_limit(10**9)
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
E={}
for r in csv.DictReader(open(S+'/research/RS5/EDITS.tsv',errors='replace'),delimiter='\t',quoting=3):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])
    if m and r['group'] in('link-only names','retail destructors','deleting destructors'): E[m[1]]=r
HOME=dict(x.split(':') for x in '009a0880:0099ef40 00a0d5f0:00a0d530 00ad01f0:0041c7e0 004347d0:00405f40 00c46ed0:00405f40 0044ac20:00991e10 0044c160:00a7bf70 0044f6a0:00a7bf70 00676ad0:00a7bf70 005ba222:00cd2410 00755c60:004b8330 008e3150:008e2db0 00a4ab10:00a4a8c0 00a7ef90:00a7d520 00a8d190:00a03870 00a70130:00a6f390 00a7dad0:00450ba0 00a7daf0:00450ba0 006fb460:004b86b0 007f3de0:0090ba20 009bdfa0:009bde90'.split())
WHOLE={'0053e880','00c45070','00cdbd00'}
for a in open(K+'rows.txt').read().split():
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
    h=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8','surrogateescape'); crlf='\r\n' in h; p=root+'/'+f
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(h)
    q=subprocess.run(['patch','-p1','-s','--no-backup-if-mismatch','--binary','-i',glob.glob(S+'/research/RS5/patches/%s.shared.diff'%a)[0]],cwd=root,capture_output=True,text=True)
    t=rd(p)
    if q.returncode or t==h: print('PATCH',a,q.stdout[:100]); continue
    H,T=h.replace('\r\n','\n').split('\n'),t.replace('\r\n','\n').split('\n'); new=E[a]['new']
    if os.path.exists(K+'fix/%s.cpp'%a): T=rd(K+'fix/%s.cpp'%a).split('\n')
    elif a=='0065e935':
        T=['// CCountedPointer<CVillageTaskHorn>::`scalar deleting destructor\'(unsigned int)','// Leaf: '+new,'// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E935; in no table.','// Name: from the destructor it calls, ~CCountedPointer<CVillageTaskHorn> 0x0065D5A0 (FableWin.pdb; declared only, retail calls the out-of-line copy).',
           '#pragma optimize("s", on)','#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY','#include "engine/CCountedPointer.h"','class CVillageTaskHorn;','namespace {','void DeleteOne(CCountedPointer<CVillageTaskHorn>* p) { delete p; }   // emits the leaf as its own COMDAT','}','']
    elif a not in WHOLE:
        out=[]; cm=lambda l:l.startswith('//') and not l.startswith('// Leaf:')
        for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,H,T,autojunk=False).get_opcodes():
            if tag=='replace' and i2-i1==j2-j1: out+=[H[i1+k] if cm(H[i1+k]) and cm(T[j1+k]) else T[j1+k] for k in range(j2-j1)]
            else: out+=T[j1:j2]
        T=out; lf=[i for i,l in enumerate(T) if l.startswith('// Leaf:')]
        nm='// Name: generated link-only name (owner decision 2026-12-21, EXTRA_RULES). '+(('0x%s has the same shape and keeps the name %s; it copies a CWideString (0x0099B720), this function a CCharString (0x0099EC30)' if a=='00755c60' else '0x%s has the same code and keeps the name %s')%(HOME[a].upper(),E[a]['old'] if len(E[a]['old'])<90 else E[a]['old'][:86]+' ...') if a in HOME else 'Three addresses (0x0042FC66, 0x00655230, 0x00CD23DA) had this template name with the same code' if a in('0042fc66','00655230','00cd23da') else 'The PDB function CEngineDebug::CPUAheadCounterCallback(unsigned long) is another one; this body only reads the time stamp counter' if a=='00c52a80' else 'x')+'; no caller, table or name set names this address.'
        if a=='007ca500': nm='// Name: generated link-only name (owner decision 2026-12-21, EXTRA_RULES): a deleting destructor that no table and no caller names; '+re.search(r'the destructor it calls, ([0-9a-f]{8})',E[a]['evidence'])[0].replace('the destructor it calls, ','it calls 0x').upper().replace('IT CALLS 0X','it calls 0x')+'.'
        if lf: T[lf[0]]='// Leaf: '+new; T.insert(lf[0]+1,nm)
        else: T.insert(1 if T[0].startswith('//') else 0,'// Leaf: '+new); T.insert(2 if T[0].startswith('//') and not T[0].startswith('// Leaf') else 1,nm)
    s='\n'.join(T); open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s.replace('\n','\r\n') if crlf else s)
print('done')
