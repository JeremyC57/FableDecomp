# header edits of the SIG_1 / ACTIONCTOR kit (add-only, off by default) -> q/engine
import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; G=S+'wt_cb4_t'
def ed(h,*ins):
    t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd=G,capture_output=True,check=True).stdout.decode(); nl='\r\n' if '\r\n' in t else '\n'
    for a,x in ins:
        a=a.replace('\n',nl); x=x.replace('\n',nl); assert t.count(a)==1,(h,t.count(a),a); t=t.replace(a,x+a)
    open(S+'lanes/CB4/q/engine/'+h,'w',newline='').write(t)
ed('CCreatureActionBase.h',('#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR\n','''#ifdef FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR
    // Opt-in (row 0x00857E40): Ego_r.pdb 0x0051B460 / FableWin.pdb 0x01DB5CB0 ??0CCreatureActionBase@@IAE@JJ@Z (protected), out of line in
    // retail at 0x00693DC0. Declaration only, no layout change.
protected:
    CCreatureActionBase(long interruptionGroup, long interruptionPriority);   // 0x00693DC0
public:
#endif
'''))
ed('CCombatActionBase.h',('#ifdef FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR\n','''#ifdef FABLE_RETAIL_CCOMBATACTIONBASE_RESETSTRIKESTATE
    // Opt-in (the constructors 0x00857E40, 0x00857F30, 0x00858030): sets the strike state to its start values. Descriptive, no PDB name. Declaration only.
public: void ResetStrikeState();                                         // 0x008561C0
#endif
'''))
