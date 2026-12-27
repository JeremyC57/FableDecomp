"""after rdme.sh: the generated text of a table kit that does not fit a tests-only kit"""
import re
p='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/C_TESTS_3/README.md'; t=open(p).read()
def cut(a,b,new=''):
    global t
    i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
a='26 rows. 0 functions take another name; the others keep theirs and only call by better names. No shared header is edited.'; assert t.count(a)==1; t=t.replace(a,'26 rows get another test. No source, header or name changes. The tables take the names of ten rows that had no line in self_symbols.tsv: ten self lines, and six binding lines in TABLE_CHANGES.tsv, each with the name that the row has in its text at HEAD.')
cut('**Called names.**','**Not a plain rename.**')
t=t.replace('**Not a plain rename.** ','**Why.** ')
cut('**Class tables, slots before and after.**','**The tests by watched function.**')
t=t.replace('**Tests.** See above.\n\n','')
a='- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places.'; i=t.index(a); j=t.index('\n',i); t=t[:i]+a+' The row texts are those of HEAD.'+t[j:]
open(p,'w').write(t)
