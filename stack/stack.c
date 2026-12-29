#include "stack.h"
#include <string.h>

/* 栈与递归 */

/* 06 客栈十二级。递归：f(0)=1, f(1)=1, f(n)=f(n-1)+f(n-2)。 */
int stair_ways(int n) {
    if (n <= 1) return 1;
    return stair_ways(n - 1) + stair_ways(n - 2);
}

/* 07 山路四十级。非递归循环，O(n) 时间、O(1) 空间。 */
int stair_ways_fast(int n) {
    if (n <= 1) return 1;
    int a = 1, b = 1;
    for (int i = 2; i <= n; ++i) {
        int c = a + b;
        a = b;
        b = c;
    }
    return b;
}

/* 11 未了的心愿。完成栈顶并接收一组优先于旧任务的新嘱托，失败时整栈不变。 */
int update_tasks(TaskStack *s, int done, const int next[], int n) {
    if (!s || n < 0 || n > TASK_CAP || done < 0) return -1;
    if (n > 0 && !next) return -1;

    /* 完成操作只能针对当前栈顶。 */
    if (done != 0) {
        if (s->size <= 0 || s->data[s->size - 1] != done) return -1;
    }

    int base = s->size - (done != 0 ? 1 : 0);
    if (base + n > TASK_CAP) return -1;

    /* 用编号表查重：操作前的所有任务（含本次完成的）都不许再出现。 */
    unsigned char used[TASK_MAX_ID + 1] = {0};
    for (int i = 0; i < s->size; ++i) {
        int id = s->data[i];
        if (id < 1 || id > TASK_MAX_ID) return -1;
        used[id] = 1;
    }
    for (int i = 0; i < n; ++i) {
        int id = next[i];
        if (id < 1 || id > TASK_MAX_ID || used[id]) return -1;
        used[id] = 1;
    }

    /* 全部校验通过后再改栈：next[0] 最先做，压到栈顶。 */
    s->size = base;
    for (int i = n - 1; i >= 0; --i) {
        s->data[s->size++] = next[i];
    }
    return s->size == 0 ? 0 : s->data[s->size - 1];
}
