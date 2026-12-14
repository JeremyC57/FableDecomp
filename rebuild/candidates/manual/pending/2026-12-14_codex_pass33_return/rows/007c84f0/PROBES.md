# 007C84F0 · std::find<CThingGameObject**, CThingGameObject*>

STLport dispatch to 007C8130. Caller 007C81F0 searches the CThingGameObject pointer history. The wrapper and unrolled loop rebind exactly.

The wrapper takes two iterator arguments and a constant reference. It passes the random access tag to the same registered specialization used in the collision callback. There is no direct call to this wrapper. Its identity follows the template dispatch and the callee specialization, per the STLport spelling rule in EXTRA_RULES. Both the 18-byte wrapper and 112-byte loop are selectable. MS LINK accepted the separate landed 007C8130 object in both orders and both executables passed.
