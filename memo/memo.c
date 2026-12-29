#include "memo.h"

/* 16 往事如烟 · 行记中的对白检索 */

/* 尾部追加记录，头插到人物链。 */
int memo_append(Memo *book, Dialogue line) {
    if (!book || book->size >= MEMO_CAP) return 0;
    if (line.speaker < 0 || line.speaker >= MEMO_ROLES) return 0;

    MemoNode *node = malloc(sizeof *node);
    if (!node) return 0;
    int id = book->size;
    book->lines[id] = line;
    node->id = id;
    node->next = book->head[line.speaker];
    book->head[line.speaker] = node;
    book->size = id + 1;
    return 1;
}

/* BF 子串匹配，空关键词匹配任意文本。 */
int memo_contains(const char *text, const char *word) {
    if (!word[0]) return 1;
    int m = 0;
    while (word[m]) ++m;
    for (int i = 0; text[i]; ++i) {
        int j = 0;
        while (j < m && text[i + j] == word[j]) ++j;
        if (j == m) return 1;
    }
    return 0;
}

/* 按人物链或全表倒序筛选，先筛章节再匹配关键词。 */
int memo_find(const Memo *book, int speaker, int chapter, const char *word, int out[]) {
    int count = 0;
    if (speaker == -1) {
        for (int i = book->size - 1; i >= 0; --i) {
            const Dialogue *d = &book->lines[i];
            if (chapter && d->chapter != chapter) continue;
            if (memo_contains(d->text, word)) out[count++] = i;
        }
    } else {
        for (const MemoNode *p = book->head[speaker]; p; p = p->next) {
            const Dialogue *d = &book->lines[p->id];
            if (chapter && d->chapter != chapter) continue;
            if (memo_contains(d->text, word)) out[count++] = p->id;
        }
    }
    return count;
}

/* 从 id 向两边各取至多两句，遇到不同章节或场景立即停。 */
void memo_context(const Memo *book, int id, int range[2]) {
    const Dialogue *ref = &book->lines[id];
    int lo = id, hi = id;
    for (int i = 1; i <= 2 && lo - 1 >= 0; ++i) {
        const Dialogue *d = &book->lines[lo - 1];
        if (d->chapter != ref->chapter || d->scene != ref->scene) break;
        --lo;
    }
    for (int i = 1; i <= 2 && hi + 1 < book->size; ++i) {
        const Dialogue *d = &book->lines[hi + 1];
        if (d->chapter != ref->chapter || d->scene != ref->scene) break;
        ++hi;
    }
    range[0] = lo;
    range[1] = hi;
}

/* 逐条拆链，释放前保存 next。 */
void memo_clear(Memo *book) {
    for (int i = 0; i < MEMO_ROLES; ++i) {
        MemoNode *p = book->head[i];
        while (p) {
            MemoNode *next = p->next;
            free(p);
            p = next;
        }
        book->head[i] = NULL;
    }
    book->size = 0;
}
