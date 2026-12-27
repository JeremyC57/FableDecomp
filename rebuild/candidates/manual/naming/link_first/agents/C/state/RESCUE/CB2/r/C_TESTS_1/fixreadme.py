"""after rdme.sh: the generated text of a table kit that does not fit a tests-only kit"""
import re
p='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/C_TESTS_1/README.md'; t=open(p).read()
def cut(a,b,new=''):
    global t
    i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
cut('17 rows. 0 functions take','**Own names.**','17 rows get another test. No source, header or name changes; four rows get another PassPattern in the catalog.\n\n')
cut('**Own names.**','**Flags.**')
t=t.replace('**Flags.** CompilerFlags of the catalog','**PassPattern** of the catalog')
t=t.replace('**Not a plain rename.** ','**Why.** ')
cut('**Class tables, slots before and after.**','**Tests that link')
t=t.replace('**Tests.** See above.\n\n','')
a='- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places.'; i=t.index(a); j=t.index('\n',i); t=t[:i]+a+' The row texts are those of HEAD.'+t[j:]
open(p,'w').write(t)
