#ifndef LISTNODE_HEADER_FILE_h
#define LISTNODE_HEADER_FILE_h

/**
 * Definition for singly-linked list.
 *
 * See tasks: 2, 19, 21, 23, 25, 61, 82, 86, 92, 141, 206.
 */
struct ListNode {
    int val;
    ListNode* next;

    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

#endif
