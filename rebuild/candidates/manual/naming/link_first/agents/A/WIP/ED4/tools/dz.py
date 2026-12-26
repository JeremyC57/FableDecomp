"""dz.py ADDR... : reachable retail code of each address"""
import os,sys
src=open(os.environ['L']+'/tools/samecode.py').read().split('for m in re.finditer')[0]; A=sys.argv[1:]; sys.argv=['x','/dev/null']; exec(src)
SSS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for a in A:
    print('==',a,SSS.get(a,'')[:120])
    for q in dis(int(a,16)):
        t=q[2]; n=SSS.get('%08x'%int(t,16),'')[:90] if t.startswith('0x') and q[1] in('call','jmp') else ''
        print('  %x %s %s %s'%(int(a,16)+q[0],q[1],t,n))
