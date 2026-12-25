import re,subprocess,sys,csv,os,struct,bisect
from capstone import *
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; W=S+'/wt_cb4_t'
os.chdir(W)
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if re.match(r'[0-9a-f]{8}\t',l)}
lay={}
for l in open('ghidra_out/struct_layouts_egor.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if len(c)>=5 and ('map<' in c[3] or 'set<' in c[3] or 'AbilityStat' in c[3]) : lay.setdefault(c[0],[]).append((int(c[2]),c[3].split(',std::less')[0].split(',CCompare')[0],c[4]))
starts=sorted(int(a,16) for a in SS)
d=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',d,0x3c)[0]; k=struct.unpack_from('<H',d,e+6)[0]; o=e+24+struct.unpack_from('<H',d,e+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(k)]
def off(a):
    for vs,va,rs,ro in sec:
        if va<=a-0x400000<va+max(vs,rs): return a-0x400000-va+ro
M={a:n for a,n in SS.items() if 'map_T_' in n or n.startswith('??0?$map@') or n.startswith('??0?$set@')}
T=[a for a in SS if 'map_T_' in SS[a]]
fn={}
for a in T:
    out=subprocess.run(['bash',L+'/tools/callers.sh',a],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    for c in re.findall(r"'([0-9a-f]{8})'",out.split('stored')[0]):
        v=int(c,16); i=bisect.bisect_right(starts,v)-1; fn.setdefault(starts[i],set()).add(a)
md=Cs(CS_ARCH_X86,CS_MODE_32)
for f in sorted(fn):
    n=starts[bisect.bisect_right(starts,f)]-f; nm=SS['%08x'%f]; m=re.match(r'\?\?0(\w+)@',nm); cl=m[1] if m else ''
    print('=====%08x %s'%(f,nm[:100])); lea={}
    for x in md.disasm(d[off(f):off(f)+min(n,6000)],f):
        q=re.match(r'(e..), \[(e(?:si|di|bx|bp)) \+ (0x[0-9a-f]+|\d+)\]',x.op_str)
        if x.mnemonic=='lea' and q: lea[q[1]]=int(q[3],0)
        elif x.mnemonic=='mov' and re.match(r'ecx, (esi|edi|ebx|eax)$',x.op_str): lea['ecx']=lea.get(x.op_str[5:],0)
        elif x.mnemonic=='call' and x.op_str.startswith('0x'):
            t='%08x'%int(x.op_str,16)
            if t in M: print('   +%x %s %s'%(lea.get('ecx',-1),t,M[t][:70] if 'map_T_' not in M[t] else '<<<'))
            lea.pop('ecx',None)
    for y in lay.get(cl,[]): print('      PDB +%x %s %s'%y)
