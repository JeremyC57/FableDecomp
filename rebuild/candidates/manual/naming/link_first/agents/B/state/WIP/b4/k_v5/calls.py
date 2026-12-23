import sys,struct,subprocess,re
W='/opt/fable_lane/p9_b4/w2/'; sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
sz={'00411db0':339,'0047c140':270,'0052b9d0':334,'00720f40':270,'00759290':294,'008f6bb0':234,'0098d240':222}
for a,n in sz.items():
    va=int(a,16); b=bytes(pk_all.rd(va,n)); open('/tmp/claude-0/s/122511132393/scratchpad/r.bin','wb').write(b)
    d=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--no-show-raw-insn','--adjust-vma=0x%x'%va,'/tmp/claude-0/s/122511132393/scratchpad/r.bin'],capture_output=True,text=True).stdout.split('\n')
    I=[l.split('\t',1) for l in d if '\t' in l]; I=[(x[0].strip().rstrip(':'),x[1].strip()) for x in I]
    print('==',a,I[-1])
    for i,(o,t) in enumerate(I):
        if t.startswith('call'): 
            pre=[(p,q) for p,q in I[max(0,i-14):i] if re.match(r'(mov|lea|sub|add|xor) +(ecx|edx),|push',q)]
            print('  ',o,re.sub(' +',' ',t),'|',' ; '.join('%s %s'%(p[-3:],re.sub(' +',' ',q)) for p,q in pre[-7:]))
