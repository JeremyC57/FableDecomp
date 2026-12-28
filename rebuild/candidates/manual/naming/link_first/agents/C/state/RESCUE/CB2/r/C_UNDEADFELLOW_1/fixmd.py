f='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/C_UNDEADFELLOW_1/README.md'; t=open(f).read()
def r(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a[:90]); t=t.replace(a,b)
r('''**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|

''','')
r('1 rows. 0 functions take another name; the others keep theirs and only call by better names.','1 row. No function and no call takes another name.')
r('so that five class tables were short','so that four class tables were short')
r('(0 others, 0 slots without a row).','(0 others; the two pure slots of CPredicateBase hold __purecall).')
r('The kit has 1 rows.','The kit has 1 row.')
open(f,'w').write(t)
