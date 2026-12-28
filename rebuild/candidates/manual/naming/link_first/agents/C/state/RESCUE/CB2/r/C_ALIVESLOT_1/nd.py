# nd.py ADDR OBJ [-v]: opcode diff against Fable.exe with addresses and data immediates blanked
import subprocess,sys,re,difflib
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'
def n(l):
    l=re.sub(r'^\s*[0-9a-f]+\s+','',l.rstrip()); l=re.sub(r'^(j[a-z]+|call) 0x[0-9a-f]+',r'\1',l); l=re.sub(r'\b0x(1[2-4][0-9a-f]{5}|[4-9a-f][0-9a-f]{5})\b','0',l); return l
a=subprocess.run(['python3',L+'tools/objdis.py',sys.argv[2],r'^\?Main@|^\?IsRunnable|^\?IsStillValid|^\?GetPaymentRequest'],capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout.splitlines()[1:]
import struct,capstone
ad=int(sys.argv[1],16); SZ={0xda6d50:1159,0xda7830:1269,0xef87d0:1003}.get(ad) or int(sys.argv[3],0)
eb=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',eb,60)[0]; so=pe+24+struct.unpack_from('<H',eb,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',eb,so+8)
o=rp+ad-0x400000-va; b=['%x %s %s'%(q.address-ad,q.mnemonic,q.op_str) for q in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(eb[o:o+SZ],ad)]
if '-s' in sys.argv:
    n0=n; n=lambda l: re.sub(r'esp \+ 0x[0-9a-f]+','esp + N',n0(l))
# cut after the last ret of the function (objects' own length + 5 %)
A=[n(x) for x in a]; B=[n(x) for x in b]
d=[x for x in difflib.unified_diff(A,B,lineterm='',n=2)][2:]
print(sys.argv[2].split('/')[-1],'obj',len(A),'exe',len(B),'diff',sum(x[0] in '+-' for x in d))
if '-v' in sys.argv: print('\n'.join(d))
