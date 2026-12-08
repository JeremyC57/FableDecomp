# ocsurvey.py <addr>...: per OnCreate row: retail calls (minus new/Reset/PushAction/OnCreate/delete) and vtable stores, with manifest labels
import sys,subprocess,os,re
W=os.environ['W']; E=os.environ['FABLE_EXE']
man={}
for l in open(W+'/rebuild/manifest/functions.tsv'):
    q=l.split('\t')
    if len(q)>3: man[q[0]]=(q[2]+'::'+q[1],q[5] if len(q)>5 else '')
skip={'bfea1a','905fd0','8b0b10','8b0650','bfe9bc'}
for a in sys.argv[1:]:
    ln=int(open(W+'/rebuild/oracles/auto-re-candidates.tsv').read().split('\n'+a+'\t',1)[1].split('\t')[1]) if False else 0x200
    out=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn','--start-address=0x'+a,'--stop-address=0x%x'%(int(a,16)+0x200),E],capture_output=True,text=True).stdout
    items=[]
    for l in out.split('\n'):
        m=re.search(r'call\s+0x([0-9a-f]+)',l)
        if m and m.group(1) not in skip: t=m.group(1).zfill(8); items.append('C:'+t+'='+man.get(t,('?',))[0][:40])
        m=re.search(r'mov\s+DWORD PTR \[e..\],0x(12[0-9a-f]{5})',l)
        if m: items.append('V:'+m.group(1))
        if re.search(r'\tret',l): break
    print(a,' '.join(items))
