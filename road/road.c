#include "road.h"
#include <string.h>

/* 18 来时路 */

/* 1. 原地反转最新在前的单链表，返回最早的结点。 */
Event *road_reverse(Event *head) {
    Event *prev = NULL;
    Event *cur = head;
    while (cur) {
        Event *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

/* 2. 只读正序链表，统计地点首次到达顺序、次数、累计秒数与人物发言。 */
void road_summary(const Event *head, Summary *out) {
    int unknown[PLACES] = {0};
    int seen[PLACES] = {0};
    int last_place = -1;
    for (const Event *e = head; e; e = e->next) {
        int p = e->place;
        if (!seen[p]) {
            seen[p] = 1;
            out->order[out->size++] = p;
        }
        if (p != last_place) {
            ++out->visits[p];
            last_place = p;
        }
        if (e->stay < 0) unknown[p] = 1;
        else out->time[p] += e->stay;

        int a = e->actor;
        if (a >= 0) {
            if (out->count[a] == 0) out->first[a] = e->id;
            out->last[a] = e->id;
            ++out->count[a];
        }
    }
    for (int p = 0; p < PLACES; ++p) {
        if (unknown[p]) out->time[p] = -1;
    }
}

/* 3. 先给每个有对白的章节各取一句，再按权重补足至 12 句，最后按时间升序输出。 */
int road_pick(const Event *head, int out[CLIPS]) {
    int chosen[CLIPS], count = 0;

    /* 第一轮：每个有对白的章节选权重最大、同权编号最小的一句。 */
    for (int ch = 1; ch <= ROAD_CHAPTERS; ++ch) {
        const Event *best = NULL;
        for (const Event *e = head; e; e = e->next) {
            if (e->chapter != ch || e->weight <= 0) continue;
            if (!best || e->weight > best->weight ||
                (e->weight == best->weight && e->id < best->id)) {
                best = e;
            }
        }
        if (best) chosen[count++] = best->id;
    }

    /* 第二轮：从剩余对白中按权重降序、同权编号小者优先补足。 */
    while (count < CLIPS) {
        const Event *best = NULL;
        for (const Event *e = head; e; e = e->next) {
            if (e->weight <= 0) continue;
            int used = 0;
            for (int i = 0; i < count; ++i) if (chosen[i] == e->id) { used = 1; break; }
            if (used) continue;
            if (!best || e->weight > best->weight ||
                (e->weight == best->weight && e->id < best->id)) {
                best = e;
            }
        }
        if (!best) break;
        chosen[count++] = best->id;
    }

    /* 按时间升序（事件编号升序）输出。 */
    for (int i = 1; i < count; ++i) {
        int key = chosen[i], j = i - 1;
        while (j >= 0 && chosen[j] > key) { chosen[j + 1] = chosen[j]; --j; }
        chosen[j + 1] = key;
    }
    for (int i = 0; i < count; ++i) out[i] = chosen[i];
    return count;
}

/* 4. 统计通过题数、编译总数、首次即通过题数、运行最多的题号。 */
void road_study(const Practice tasks[TASKS], Study *out) {
    int best_runs = 0;
    for (int i = 0; i < TASKS; ++i) {
        out->passed += tasks[i].passed != 0;
        out->runs += tasks[i].runs;
        out->once += tasks[i].firstWin == 1;
        if (tasks[i].runs > best_runs) {
            best_runs = tasks[i].runs;
            out->most = i + 1;
        }
    }
}

/* 选做 90 秒剪辑：枚举子集，满足预算且每章至少一句，取权重和最大。 */
int road_cut(const Event clips[], int n, int budget, int out[CLIPS]) {
    if (n <= 0) return 0;
    int best_mask = -1, best_weight = -1;
    int total = 1 << n;
    for (int mask = 0; mask < total; ++mask) {
        int seconds = 0, weight = 0;
        int chapter_has[ROAD_CHAPTERS + 1] = {0};
        for (int i = 0; i < n; ++i) {
            if (!(mask & (1 << i))) continue;
            seconds += clips[i].seconds;
            weight += clips[i].weight;
            chapter_has[clips[i].chapter] = 1;
        }
        if (seconds > budget) continue;
        int ok = 1;
        for (int ch = 1; ch <= ROAD_CHAPTERS; ++ch) {
            int present = 0;
            for (int i = 0; i < n; ++i) {
                if (clips[i].chapter == ch) { present = 1; break; }
            }
            if (present && !chapter_has[ch]) { ok = 0; break; }
        }
        if (!ok) continue;
        if (weight > best_weight) {
            best_weight = weight;
            best_mask = mask;
        }
    }
    if (best_mask < 0) return -1;
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (best_mask & (1 << i)) out[count++] = clips[i].id;
    }
    return count;
}
