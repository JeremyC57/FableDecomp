import subprocess,sys,re
from collections import Counter
for f in sys.argv[1:]:
    t=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',f],capture_output=True,text=True).stdout
    c=Counter(re.findall(r'REL32\s+(\S+)',t)); print(f[-17:-9],' '.join('%d×%s'%(n,re.sub(r'VCScriptGameResourceObject','V',s)[:60]) for s,n in c.items() if re.search('Resource|Counted|PImp|Imp|map|Base|delete|_M_|malloc|free|3@YAX|Words|Cast|Destroy|Construct|Thing@@|Local',s) and 'CCharString@@QAE@' not in s))
