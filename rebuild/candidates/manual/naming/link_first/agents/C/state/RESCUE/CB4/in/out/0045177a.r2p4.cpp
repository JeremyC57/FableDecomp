#pragma optimize("s",on)
struct ListNodeEntry { unsigned char state; unsigned char padding[3]; unsigned long payload; ListNodeEntry* next; ListNodeEntry* prev; };
struct ListNodeOwner_0045177a { void** AllocateNode(unsigned long variant); ListNodeEntry* node; unsigned long count; ListNodeOwner_0045177a* ListNode_Init_C(unsigned long unused, unsigned long variant); };
ListNodeOwner_0045177a* ListNodeOwner_0045177a::ListNode_Init_C(unsigned long, unsigned long variant) { AllocateNode(variant); count=0; node->state=0; node->payload=0; node->next=node; node->prev=node; return this; }