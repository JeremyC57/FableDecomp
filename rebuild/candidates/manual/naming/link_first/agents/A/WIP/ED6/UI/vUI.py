"""vUI.py : wrong variants of 00429cfb (header copy); its own-object test must fail"""
import os
M='stlport/fable_map.h'; a='00429cfb'
IN='    static _Rb_tree_node_base* __cdecl _M_increment(_Rb_tree_node_base* node) {\n        if(node->_M_right!=0) {\n            node=node->_M_right;\n            while(node->_M_left!=0) node=node->_M_left;\n        } else {\n            _Rb_tree_node_base* parent=node->_M_parent;\n            while(node==parent->_M_right) {node=parent;parent=parent->_M_parent;}'
V=[(a,'not to the leftmost',IN,IN.replace('            while(node->_M_left!=0) node=node->_M_left;\n',''),M),(a,'one step up only',IN,IN.replace('while(node==parent','if(node==parent'),M),(a,'goes left first',IN,IN.replace('node=node->_M_right;\n            while(node->_M_left!=0) node=node->_M_left;','node=node->_M_right;\n            while(node->_M_right!=0) node=node->_M_right;'),M),
   (a,'never climbs',IN,IN.replace('            while(node==parent->_M_right) {node=parent;parent=parent->_M_parent;}',''),M)]
