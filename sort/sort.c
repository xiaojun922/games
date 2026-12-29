#include "sort.h"
#include <stdlib.h>

/* 排序与稳定分组 */

/* 08 听天由命。Fisher-Yates：从右向左，每轮对剩余元素个数取余。 */
void shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }
}

/* 13 谁在前面。直接插入排序原下标，按 y 升序，同高保持输入次序。 */
int draw_order(const int y[], int n, int order[]) {
    for (int i = 0; i < n; ++i) {
        int key = i;
        int j = i - 1;
        while (j >= 0 && y[order[j]] > y[key]) {
            order[j + 1] = order[j];
            --j;
        }
        order[j + 1] = key;
    }
    return n;
}
