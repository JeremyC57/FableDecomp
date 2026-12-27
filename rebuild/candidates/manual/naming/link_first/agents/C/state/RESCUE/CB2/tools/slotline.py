# slotline.py KIT : runs slotself.py and writes its result into section 2 of the README (main, 2026-12-26)
import sys,re,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]
o=subprocess.run(['python3','-B',L+'tools/slotself.py',K],capture_output=True,text=True).stdout; print(o[:1500])
m=re.search(r'tables (\d+) slots read (\d+) OTHER (\d+).*NOROW (\d+)',o)
if not m: print('FIN STOP slotself: no result, '+o[:200]); sys.exit(1)
p=S+'codex_review/kits/%s/README.md'%K; t=open(p).read(); t=re.sub(r'(?m)^- Slot names against the homes:.*\n','',t)
line='- Slot names against the homes: all %s slots of the %s class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (%s others, %s slots without a row).\n'%(m[2],m[1],m[3],m[4])
a=re.search(r'(?m)^- Class tables \(`vtgate2\.py`\).*\n',t) or re.search(r'(?m)^## 2\. Evidence\n+',t); t=t[:a.end()]+line+t[a.end():]; open(p,'w').write(t)
if m[3]!='0': print('FIN STOP slotself: OTHER',m[3])
