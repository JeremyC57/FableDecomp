FM='stlport/fable_map.h'; TC='''        this->_M_header._M_data->_M_left=this->_M_header._M_data;
        this->_M_header._M_data->_M_parent=0;
        this->_M_header._M_data->_M_right=this->_M_header._M_data;
        _M_node_count=0;
    }
}
}
#pragma optimize("", on)
#endif

#if defined(FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28)'''
V=[
('008942c0','other event','MESSAGE_EVENT_CHEST_OPENING_CANCELLED','(EMessageEventType)71'),
('008942c0','message kept','mgr->RemoveMessage(obj);',''),
('008942c0','always true','return true;}return false;','return true;}return true;'),
('008942c0','no lower bound asked','reinterpret_cast<const CGameScriptInterface*>(methods)->GetMinWorldFrameForMessages();',''),
('00d1e310','pushable','SetIsPushableByHero(Me, false)','SetIsPushableByHero(Me, true)'),
('00d1e310','other village','"VILLAGE_KNOTHOLEGLADE"','"VILLAGE_KNOTHOLEGLAD"'),
('00d1e310','village attached to itself','EntityAttachToVillage(Me, Interface','EntityAttachToVillage(Interface->GetThingWithScriptName(village), Interface'),
('00d1e310','not attached','    Interface->EntityAttachToVillage(Me, Interface->GetThingWithScriptName(village));','    Interface->GetThingWithScriptName(village);'),
('009f9a50','count kept',TC,TC.replace('        _M_node_count=0;\n',''),FM),
('009f9a50','right link kept',TC,TC.replace('        this->_M_header._M_data->_M_right=this->_M_header._M_data;\n',''),FM),
('009f9a50','root kept',TC,TC.replace('        this->_M_header._M_data->_M_parent=0;\n',''),FM),
('0045228f','no key check','    CheckCRC("");\n',''),
('0045228f','other key','    CheckCRC("");\n    switch','    CheckCRC("D");\n    switch'),
('0045228f','load and save swapped','case MODE_LOAD_BINARY:\n        value.TransferBinaryIn(*PLoadStream);\n        break;\n    case MODE_SAVE_BINARY:','case MODE_SAVE_BINARY:\n        value.TransferBinaryIn(*PLoadStream);\n        break;\n    case MODE_LOAD_BINARY:'),
]
