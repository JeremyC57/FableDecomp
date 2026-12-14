# descriptive_ev.py <held5 scratch> <codex extract> <out DESCRIPTIVE.tsv> : the rebuild/oracles/descriptive_names.tsv lines for every staged row of the
# CSoundEvent landing (address, symbol = the row's Leaf, basis, note) and what to do with the line the table has today (add / replace / keep).
import sys,re
H,X,out=sys.argv[1:4]; RE=H+'/root_ev'
cod={}
for f in (X+'/DESCRIPTIVE.tsv',X+'/owner-checks/eventunit63/DESCRIPTIVE.tsv',X+'/rows/00c20720/compatibility/event-managers/DESCRIPTIVE.tsv'):
    for l in open(f,encoding='utf-8',errors='replace').read().splitlines()[1:]:
        q=l.split('\t')
        if len(q)>=4: cod.setdefault((q[0].lower(),q[1]),(q[2],q[3]))
mine={
'00c20850':'Enters state 2 "Waiting for data" (state strings of Describe 0x00C21040): CheckState(1), adds the event to the manager list the state-2 exit 0x00C20920 removes it from, sets the state word to 2. Landed name kept.',
'00c20920':'Leaves state 2 "Waiting for data": CheckState(2), removes the event from the waiting-for-data list, state 1. Counterpart of WaitForData 0x00C20850. Landed name kept.',
'00c20b00':'Enters state 5 "Playing using virtual player": CheckState(1), starts the embedded virtual player (+0x78) with the sample, the playback position record at +4 and the holder pitch, state 5. Landed name kept.',
'00c20b50':'Leaves state 6 "Playing using physical player": detaches the physical player (+0xA0), drops the stream buffer user count (0x00C26480, catalog CStreamBuffer::RemoveUsers) and returns the buffer from +0xA4. Landed name kept; the returned type follows the catalog class of 0x00C26410 / 0x00C26480 (CStreamBuffer, was the stand-in CSoundChannel).',
'00c20bb0':'Leaves state 5 "Playing using virtual player": CheckState(5), the virtual player writes its position back to the record at +4, state 1. Landed name kept.',
'00c20ce0':'Stores the priority at +0x14 and, in the states that hold a stream buffer or a list entry, re-registers it under the new priority (RemoveUsers / AddUsers with priority or priority * 2; list Remove / Add). Describe prints the same word after "Priority=". Landed name kept.',
'00c20e80':'Called only by vftable slot 6 (0x00C21310), which forwards its two float arguments in spatial mode; hands them to the position holder at +0x38 (0x00C34530, landed self ?SetPosition@CPositionHolder@@QAE_NMM@Z) and sets dirty bits 1 and 2 when it reports a change. Was MarkIfMatches(long, long): the arguments are floats and the callee sets, it does not compare.',
'00c21040':'Builds the debug text of an event: "EventId(", "), Priority=", ", State=\'" with the five state strings, "\', offset(", "), loops(", "Emitter ID = ", "3D(" / "2D(", "base gain(", "user gain(". Returns the string by value. Landed name kept.',
'00c20c10':'Reads the playback position record (GetPlaybackPosition 0x00C20BE0) and returns true when its loop count is not zero or its progress word is below 1.0. Landed name kept: libpk/CSoundEventGroup.h and the landed caller 0x00C11230 CheckExisting use it. With the record read as a position (offset, loops) the test means "playback not finished"; a better name is left to a later naming pass.',
'00c21380':'vftable slot 9 of 0x012B3674: reads the playback position record through GetPlaybackPosition 0x00C20BE0, returns its first word as a float and stores the second through the pointer. Landed name kept; with the record read as a position the pair is (progress, loops), so the name is a candidate for a later rename.',
'00c213b0':'vftable slot 10 of 0x012B3674: forwards to GetPlaybackKind() 0x00C206E0 (landed self ?GetPlaybackKind@CSoundEvent@@QAEJXZ: waiting 0, virtual 1, physical 2, else -1) and ignores its manager argument. Was the placeholder CClass_00c213b0::ForwardIgnoringArgs_00c213b0; the name is the one libpk/CSoundEventGroup.h declares for the slot.',
'00c21d50':'vftable slot 0 of 0x012B3674: returns the address of the long at +0x0C. Was the placeholder T::GetAddr; the name is the one libpk/CSoundEventGroup.h declares for the slot.',
'00c21560':'Leaves whichever of states 2..6 the event is in through that state\'s exit (0x00C20920, 0x00C209C0, 0x00C208E0, 0x00C20BB0, 0x00C20B50) and ends in state 1. Landed name kept.',
}
repo={}
for l in open('/home/user/FableDecomp/rebuild/oracles/descriptive_names.tsv',encoding='utf-8',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); repo[q[0]]=q
ps=open(RE+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
L=['action\taddress\tsymbol\tbasis\tnote\tline_today']; miss=[]
SKIP={'00c12270','00c12300','00c11950','00c239b0','00c12680','00c10cd0'}   # landed callers outside the window: their own names are not changed here
for a in open(H+'/ALLADDR.txt').read().split():
    if a in SKIP: continue
    src=open(RE+'/rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(); leaf=re.search(r'^// Leaf:\s*(\S+)',src,re.M).group(1)
    if (a,leaf) in cod: basis,note=cod[(a,leaf)]
    elif a in mine: basis,note='style',mine[a]
    else:
        c=[k for k in cod if k[0]==a]
        if c: basis,note=cod[c[0]]; note='[Codex wrote this for '+c[0][1]+'] '+note
        else: miss.append(a); continue
    today=repo.get(a); act='add' if not today else ('keep' if today[1]==leaf else 'replace')
    L.append('\t'.join([act,a,leaf,basis,note,(today[1] if today else '-')]))
# vftable slot functions of 0x012B3674 that are not rows yet: named only through the unit's ??_7CSoundEvent@@6B@ (libpk/CSoundEventGroup.h)
for a,sym,note in (('00c20fd0','?ResetLevel@CSoundEvent@@UAEXPAUCSoundEventManager@@@Z','vftable slot 1, not a row yet (5 B): a jump to RestartPlayback 0x00C20DF0. Header name of the virtual wrapper; with the record read as a playback position it is a candidate for a later rename.'),
                   ('00c20ff0','?SetUserGain@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z','vftable slot 2, not a row yet (13 B): forwards its float to SetUserGain 0x00C20C80 and ignores the manager.'),
                   ('00c21000','?SetPlaybackParameter@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z','vftable slot 3, not a row yet (13 B): forwards its float to SetUserPitch 0x00C20C50 and ignores the manager. Header name; SetUserPitch would be the more exact one (a candidate for a later rename).'),
                   ('00c20fe0','?QueryAudible@CSoundEvent@@UAE_NPAUCSoundEventManager@@@Z','vftable slot 11, not a row yet (5 B): a jump to IsAudible 0x00C20C10.')):
    L.append('\t'.join(['add' if a not in repo else ('keep' if repo[a][1]==sym else 'replace'),a,sym,'style',note,(repo[a][1] if a in repo else '-')]))
open(out,'w').write('\n'.join(L)+'\n'); import collections; print(collections.Counter(l.split('\t')[0] for l in L[1:]),'missing',miss)
