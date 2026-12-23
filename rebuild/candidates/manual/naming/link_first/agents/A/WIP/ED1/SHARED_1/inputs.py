"""inputs.py : DESCRIPTIVE, MANIFEST_RELABEL, LABELS of E1_SHARED_1"""
import os
d=os.environ['KEEP']+'/SHARED_1/'; man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); man[q[0]]=(q[1],q[2])
rows=open(d+'rows.txt').read().split(); leaf={l.split('\t')[0]:l.split('\t')[5] for l in open(d+'E1_SHARED_1.tsv')}
D=['action\taddress\tsymbol\tbasis\tnote']; M=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; B=['address\tname\tevidence']
P={'005ecfd0':('CTCCameraPointDefinitionBase','GetPointType<CTCCameraPointScripted>','Ego_r + FableWin + Ego_d, tc_tavern_game.obj; compares with 6, CAMERA_POINT_TYPE_SCRIPTED'),
'0087b7e0':('CTCCameraPointDefinitionBase','GetPointType<CTCCameraPointFixedDolly>','FableWin + Ego_d, cm_fixed_dolly.obj; compares with 1, CAMERA_POINT_TYPE_FIXED_DOLLY'),
'0087b9f0':('CTCCameraPointDefinitionBase','GetPointType<CTCCameraPointTrack>','FableWin + Ego_d, cm_camera_track.obj; compares with 3, CAMERA_POINT_TYPE_TRACK'),
'00850780':('CTCCameraPointDefinitionBase','GetPointType<CTCCameraPointFixedPoint>','FableWin + Ego_d, cm_snap_to_point.obj, const; compares with 0, CAMERA_POINT_TYPE_FIXED_POINT'),
'00737160':('CCombatAbilityData','GetDataType<CCombatAbilityBlockingData>','FableWin + Ego_d, tc_combat.obj; slot 3 GetCombatAbilityDataType compared with 1, COMBAT_ABILITY_DATA_BLOCK'),
'0076d850':('std','find<std::list<CIntelligentPointer<CThing const> >::const_iterator,CThing const *>','descriptive (STLport instance): calls std::__find 0x0076D760 over the same iterator'),
'00982db0':('CThingFilter_IsCreatureType','operator()','FableWin + Ego_d, ai_state_group_opinion_reaction_behaviours.obj; engine/CThingFilter_IsCreatureType.h'),
'009e23f0':('_global','GFYToX','Ego_r + FableWin, lib_global_tools.obj, directly after GFXToY as in retail')}
for a in rows:
    if a in P: m,n,e=P[a]
    else:
        c=man[a][1]; m,n='_global','ScalarDeletingDestructor_'+a; e='generated link-only: deleting destructor that calls ~%s on this; class open'%c
        D.append('\t'.join(('add',a,leaf[a],'generated:link-only:dtor-shape',"generated link-only stand-in, insufficient naming evidence: deleting destructor, no reference in Fable.exe (no call, jump, table or constant); class not determinable. It calls ~%s on this: ??_G of that class and of every class whose first member is a %s compile alike. was ??_G%s@@QAEPAXI@Z, a name shared by %s addresses"%(c,c,c,{'CCharString':'eleven','CWideString':'six'}[c]))))
    if a=='0076d850': D.append('\t'.join(('add',a,leaf[a],'one-source:stlport-member',"STLport 4.6 _algo.h find over list<CIntelligentPointer<const CThing> >::const_iterator: calls the landed std::__find 0x0076D760 over the same iterator; twin of 0x0076D6F0 over iterator; the PDB builds use another STL, FableWin.pdb has the same find over its own const_iterator")))
    if man[a]!=(n,m): M.append('\t'.join((a,m,n,man[a][0],man[a][1])))
    B.append('\t'.join((a,n if m=='_global' else m+'::'+n,e)))
for f,x in (('DESCRIPTIVE',D),('MANIFEST_RELABEL',M),('LABELS',B)): open(d+f+'.tsv','w').write('\n'.join(x)+'\n'); print(f,len(x)-1)
