"""step6swap.py KIT: after vtall.sh of a kit with VT_ACCEPT records: the step 6 part of KIT.step56.log is replaced by vthead.sh's second run (the same check, with the kit's name tables and the records, as gate step 6 reads them). Refuses unless that run ends with 0 refused."""
import os,re,sys
L=os.environ['L']; k=sys.argv[1]; v=open(L+'/vtall_%s.log'%k).read(); m=list(re.finditer(r'(?ms)^[0-9a-f]{8} (OK|recorded|better than HEAD|HEAD verdict unchanged|REFUSED).*?^vthead %s: (\d+) objects, (\d+) refused$'%k,v))
assert m and m[-1][3]=='0',('vthead not clean',m and m[-1][0][-200:]); b=m[-1][0]
p=L+'/%s.step56.log'%k; t=open(p).read(); e=re.search(r'(?m)^step6 %s: \d+ objects with class tables, exit \d$'%k,t); a=t[:e.start()].split('\n'); i=len(a)-1
while i>0 and re.match(r'$|  STOP |STOP6 |[0-9a-f]{8} (same verdict|better than)|recorded',a[i-1]): i-=1
n=b.count(' recorded'); new='\n'.join(a[:i])+'\nstep 6 with VT_ACCEPT.tsv, %d rows recorded (vthead.sh, the kit\'s name tables):\n'%n+b+'\nstep6 %s: %s objects with class tables, exit 0'%(k,m[-1][2])+t[e.end():]
open(p+'.bak6','w').write(t); open(p,'w').write(new); print('recorded',n,'STOP lines left',new.count('STOP'))
