"""joinfix.py KIT EDITED UNWIND JOINED JOINUNW HEADER: corrects the counts of k/KIT.README.md for rows that are in the kit only because an included header's text changes (readme_tabs.py counts their unwind rows as unwind rows of edited files)"""
import os,sys,re
K,e,u,j,ju,h=sys.argv[1:]; p=os.environ['L']+'/k/%s.README.md'%K; t=open(p).read()
a='%s are edited. %d are unwind rows'%(e,int(u)+int(ju)); assert t.count(a)==1,a; t=t.replace(a,'%s are edited. %s are unwind rows'%(e,u))
assert t.count('@@THINJOIN@@')==1; t=t.replace('@@THINJOIN@@','%s are not edited (%s): the text of an included header, %s, changes, their own code is the same.'%(j,'%d of them unwind rows'%int(ju),h)); open(p,'w').write(t); print(K,'fixed')
