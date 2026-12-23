import subprocess
H=subprocess.run(['git','-C','../w2','--no-optional-locks','rev-parse','--short=10','origin/FullDecomp'],capture_output=True,text=True).stdout.strip()
D=[l.rstrip('\n').split('\t') for l in open('DIFFCOPY_REF.tsv')][1:]
t='''The copies outside the kit that differ from their home (DIFFCOPY_REF.tsv, %d lines) and the proof that each does the same.
Tool: rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py (in the repository; its head describes the options and how to read the output).
Run in the root of the repository. Fable.exe is the retail program, only read. obj/<address>.obj is the object of the landed row, compiled from its source at %s
with its catalogue flags; the kit does not change these rows. spec.tsv has the lines below the first command.

== 1. All copies in one run ==

$ python3 rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py --exe Fable.exe --repo . --spec spec.tsv
'''%(len(D),H)
t+=open('ev/spec.out').read()+'exit 0\n\nspec.tsv (home, object, memory, symbol):\n'+open('ev/spec.tsv').read()
t+='\n== 2. One run for each copy, with the control ==\n\n'
o=open('ev/one.out').read(); assert o.endswith('ALL_DONE\n') and o.count('exit 0\n')==len(D) and o.count('  same  ')==len(D); t+=o[:-len('ALL_DONE\n')]
t+='== 3. The copy in a kit row that differs from its home ==\n\nnew/<address>.obj is the kit\'s object of the row.\n\n$ python3 rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py --exe Fable.exe --repo . --spec spec2.tsv\n'+open('ev/spec2.out').read()+'exit 0\n\nspec2.tsv:\n'+open('ev/spec2.tsv').read()
import os; os.makedirs('out/logs',exist_ok=True); open('out/logs/EMU_VALID.txt','w').write(t)
