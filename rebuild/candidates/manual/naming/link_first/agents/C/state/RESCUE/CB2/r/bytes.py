# bytes.py ADDR LEN : raw bytes of Fable.exe (reader of disas.py)
import sys; a,n=int(sys.argv[1],16),int(sys.argv[2]); sys.argv=['x']
src=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/disas.py').read()
i=src.index('for a') if 'for a' in src else len(src)
exec(src[:src.rfind('\n',0,i)+1]); b=rd(a,n)
for k in range(0,n,16): print('%08x'%(a+k),b[k:k+16].hex(' '))
