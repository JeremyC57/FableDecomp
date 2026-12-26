"""adiff.py ROW : side by side the asm of the row's leaf (try obj) and retail"""
import sys,os,subprocess,re,struct
r=sys.argv[1]; o=os.environ['L']+'/try/'+r+'.obj'; n=sys.argv[2]
t=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn',o],capture_output=True,text=True).stdout; i=t.index('<'+n+'>:'); t=t[t.index('\n',i)+1:]; t=t[:t.find('\n\n')] if '\n\n' in t else t
a=[re.sub(r'<.*>','',l.split('\t',1)[1]).strip() for l in t.split('\n') if '\t' in l]
d=open(os.environ['FABLE_EXE'],'rb').read(); off=int(r,16)-0x400000; open(os.environ['L']+'/try/r.bin','wb').write(d[off:off+int(sys.argv[3])])
t=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--no-show-raw-insn',os.environ['L']+'/try/r.bin'],capture_output=True,text=True).stdout
b=[l.split('\t',1)[1].strip() for l in t.split('\n') if '\t' in l]
import difflib
f=lambda s: re.sub(r'\b(0x)?[0-9a-f]{6,8}\b','ADDR',re.sub(r'^(j\w+|call) .*',r'\1',re.sub(r' +',' ',s)))
for l in difflib.unified_diff([f(x) for x in a],[f(x) for x in b],'ours','retail',lineterm='',n=2): print(l)
