#include "linked_list.h"
#include <stdlib.h>
#include <limits.h>

/* 链表 */

/* 01 封面选章，建立双向循环链表。编号 i 使用 nodes[i]，按 order 串成环。 */
int init_cover(ChapterMenu *menu, const int order[], int n) {
    if (n <= 0) {
        menu->current = NULL;
        return -1;
    }
    for (int i = 0; i < n; ++i) {
        int id = order[i];
        Chapter *c = &menu->nodes[id];
        c->id = id;
        c->prev = &menu->nodes[order[(i + n - 1) % n]];
        c->next = &menu->nodes[order[(i + 1) % n]];
    }
    menu->current = &menu->nodes[order[0]];
    return order[0];
}

/* 01 方向键。沿 prev 或 next 移动一步，只修改 current。 */
int move_cover(ChapterMenu *menu, RingOp direction) {
    if (!menu->current) return -1;
    menu->current = (direction == LEFT) ? menu->current->prev : menu->current->next;
    return menu->current->id;
}

/* 02 初得宝物。带头结点的单链表，先查找，再决定合并还是尾插。 */
int bag_add(BagNode *head, int itemId, int quantity) {
    if (head == NULL || itemId < 0 || quantity <= 0) {
        return 0;
    }

    BagNode *current = head;
    while (current->next != NULL) {
        current = current->next;
        if (current->itemId == itemId) {
            if (current->quantity > INT_MAX - quantity) return 0; /* 数量溢出 */
            current->quantity += quantity;
            return 1;
        }
    }

    BagNode *newNode = malloc(sizeof(BagNode));
    if (newNode == NULL) {
        return 0;
    }
    newNode->itemId = itemId;
    newNode->quantity = quantity;
    newNode->next = NULL;
    current->next = newNode;
    return 1;
}

/* 03 行囊用药。消耗指定数量，用完时删除并释放结点。 */
int bag_consume(BagNode *head, int itemId, int quantity) {
    if (!head || itemId < 0 || quantity <= 0) return 0;
    BagNode *prev = head;
    while (prev->next) {
        BagNode *cur = prev->next;
        if (cur->itemId == itemId) {
            if (cur->quantity < quantity) return 0;
            cur->quantity -= quantity;
            if (cur->quantity == 0) {
                prev->next = cur->next;
                free(cur);
            }
            return 1;
        }
        prev = cur;
    }
    return 0;
}

/* 10 保存游戏进度。先深拷贝新链，全部成功后才替换旧档并释放旧结点。 */
int save_game(SaveSlot *slot, const GameState *current) {
    if (!slot || !current) return 0;

    BagNode newHead = {0};
    BagNode *tail = &newHead;
    for (const BagNode *p = current->bag.next; p; p = p->next) {
        BagNode *node = malloc(sizeof *node);
        if (!node) {
            /* 分配失败：清理本次已分配的结点，保留旧存档。 */
            BagNode *q = newHead.next;
            while (q) {
                BagNode *next = q->next;
                free(q);
                q = next;
            }
            return 0;
        }
        node->itemId = p->itemId;
        node->quantity = p->quantity;
        node->next = NULL;
        tail->next = node;
        tail = node;
    }

    /* 覆盖成功：释放旧数据结点，不释放内嵌头结点。 */
    BagNode *old = slot->state.bag.next;
    while (old) {
        BagNode *next = old->next;
        free(old);
        old = next;
    }
    slot->state = *current;
    slot->state.bag.next = newHead.next;
    slot->used = 1;
    return 1;
}

/* 14 并肩作战。归并两条按 tick 非递减的静态单链表，同刻动作优先。 */
int merge_cues(Cue pool[], int action, int sound) {
    if (action == -1) return sound;
    if (sound == -1) return action;

    int head = -1, tail = -1;
    int a = action, s = sound;
    while (a != -1 || s != -1) {
        int pick;
        if (s == -1 || (a != -1 && pool[a].tick <= pool[s].tick)) {
            pick = a;
            a = pool[a].next;
        } else {
            pick = s;
            s = pool[s].next;
        }
        if (head == -1) head = pick;
        else pool[tail].next = pick;
        tail = pick;
    }
    pool[tail].next = -1;
    return head;
}
