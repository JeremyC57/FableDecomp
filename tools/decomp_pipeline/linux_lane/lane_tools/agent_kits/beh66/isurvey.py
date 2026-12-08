# isurvey.py: the inline CAIStateGroup rows (unlanded in W): push size, base-ctor target (+ its landed name), vtable, extra insns.
import os,re,subprocess,glob,sys
W=os.environ['W']; A=os.environ['A']; EXE=os.environ['FABLE_EXE']
names={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    p=l.split('\t'); names[p[0]]=p[1]
for l in open(A+'/unlanded.txt'):
    a,n,c,s,*h=l.split(); h=h[0] if h else '-'
    if not c.startswith('CAIStateGroup'): continue
    d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+int(n):x}',EXE],capture_output=True,text=True).stdout
    ins=[x.split('\t')[-1].strip() for x in d.splitlines() if re.match(r'\s+[0-9a-f]+:\t',x)]
    calls=[t for t in re.findall(r'call\s+0x([0-9a-f]+)',' '.join(ins)) if t!='bfea1a']
    vt=re.findall(r'mov\s+DWORD PTR \[esi\],0x([0-9a-f]+)',' '.join(ins))
    sz=re.search(r'push\s+0x([0-9a-f]+)',' '.join(ins))
    std=['push esi','push','call','mov esi,eax','test esi,esi','pop ecx','je','mov ecx,esi','call','mov DWORD PTR [esi]','mov eax,esi','pop esi','ret','xor eax,eax','pop esi','ret']
    odd=len(ins)!=16
    bn=names.get(calls[0].zfill(8),'?') if calls else '-'
    print('\t'.join([a,n,c,h,sz.group(1) if sz else '-',calls[0] if calls else '-',bn,vt[0] if vt else '-','ODD' if odd else 'std']))
