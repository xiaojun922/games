#include "intel.h"

/* 15 斥候密报：桶内关键词链，每个关键词挂一条编号链。 */

unsigned hash(const char *key) {
    unsigned h = 0;
    for (const unsigned char *p = (const unsigned char *)key; *p; ++p) {
        h = (31 * h + *p) % TABLE_SIZE;
    }
    return h;
}

int insert(HashTable *table, const char *key, int id) {
    unsigned b = hash(key);
    Keyword *k = table->buckets[b];
    while (k && strcmp(k->key, key) != 0) k = k->next;

    if (k) {
        /* 已有关键词：编号链尾插，重复编号跳过。 */
        IntelNode *r = k->reports;
        while (r) {
            if (r->id == id) return 0;
            if (!r->next) break;
            r = r->next;
        }
        IntelNode *node = new_report(id);
        if (!node) return -1;
        if (r) r->next = node;
        else k->reports = node;
        return 1;
    }

    /* 新关键词：先备好两个结点，确认分配成功后再接入桶头。 */
    Keyword *kw = new_keyword(key);
    if (!kw) return -1;
    IntelNode *node = new_report(id);
    if (!node) {
        free(kw);
        return -1;
    }
    kw->reports = node;
    kw->next = table->buckets[b];
    table->buckets[b] = kw;
    return 1;
}

const IntelNode *search(const HashTable *table, const char *key) {
    unsigned b = hash(key);
    for (Keyword *k = table->buckets[b]; k; k = k->next) {
        if (strcmp(k->key, key) == 0) return k->reports;
    }
    return NULL;
}
