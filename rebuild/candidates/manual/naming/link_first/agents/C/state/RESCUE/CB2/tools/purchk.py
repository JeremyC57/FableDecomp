"""purchk.py KIT [FOLDER with e/ and inc/, default lanes/CB2/r/KIT] : the purity gate of verify_and_land.py (NOT_GENUINE) on the kit's own texts before the build: r/KIT/e/*.cpp with r/KIT/inc and r/KIT/src in front of the tree. Also named: a row that
loses its // Retail-asm: line, and a row whose Fable.exe code has `fistp` without that line. 2026-12-28, C_WEATHER_1: five thin rows pointed to the included file for the addresses; the gate wants
address and instruction in the row's own line, and it stopped in step 4."""
import os,re,sys,subprocess,struct
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_coord'; K=sys.argv[1]; R=sys.argv[2] if len(sys.argv)>2 else S+'/lanes/CB2/r/'+K
os.chdir(W); os.environ['FABLE_HDR_OVERLAY']=R+'/inc'; sys.path[:0]=[W+'/tools/decomp_pipeline']
from crawl import purity as P
import capstone
exe=open(os.environ.get('FABLE_EXE') or S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',exe,60)[0]; n=struct.unpack_from('<H',exe,pe+6)[0]; o=pe+24+struct.unpack_from('<H',exe,pe+20)[0]; sec=[struct.unpack_from('<4I',exe,o+40*i+8) for i in range(n)]
def by(va,k):
    for vs,rva,rs,ro in sec:
        if rva<=va-0x400000<rva+max(vs,rs): return exe[ro+va-0x400000-rva:ro+va-0x400000-rva+k]
    return b''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
fl=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); fl={x[-12:-4]:x for x in fl if x}
size={}
for l in open('ghidra_out/coverage.tsv'):
    q=l.split('\t')
    if len(q)>3 and q[3].isdigit(): size[q[0]]=int(q[3])
bad=look=0
for f in sorted(os.listdir(R+'/e')):
    if not f.endswith('.cpp'): continue
    a=f[:-4]; t=open(R+'/e/'+f,encoding='latin-1').read(); k=P.classify(t); old=open(fl[a],encoding='latin-1').read() if a in fl else ''; ok=P.classify(old) if old else '-'
    if not P.is_genuine_kind(k): bad+=1; print('NOT_GENUINE',a,k)
    elif ok=='retail_asm' and k!='retail_asm': look+=1; print('GRADE',a,'HEAD',ok,'now',k)
    m=re.search(r'(\d+) bytes',old); z=size.get(a) or (int(m[1]) if m else 0)
    x=[i for i in md.disasm(by(int(a,16),z),int(a,16)) if i.mnemonic=='fistp']
    if x and k!='retail_asm' and k!=ok: look+=1; print('FISTP',a,k,'at',' '.join('0x%08X'%i.address for i in x[:12]))
print('PURCHK',K,'not genuine',bad,'to look at',look)
sys.exit(1 if bad or look else 0)
