#include "search.h"
#include <stdio.h>

/* 查找与集合 */

/* 12 公山梦的游戏。先计同位同值 A，再在剩余数字中配对同值异位 B。 */
void get_hint(const char *secret, const char *guess, char result[]) {
    int cnt[10] = {0};
    int a = 0, b = 0;
    int n = 0;
    while (secret[n] != '\0') ++n;

    for (int i = 0; i < n; ++i) {
        if (secret[i] == guess[i]) {
            ++a;
        } else {
            ++cnt[secret[i] - '0'];
        }
    }
    for (int i = 0; i < n; ++i) {
        if (secret[i] == guess[i]) continue;
        int d = guess[i] - '0';
        if (cnt[d] > 0) {
            --cnt[d];
            ++b;
        }
    }
    snprintf(result, HINT_CAP, "%dA%dB", a, b);
}
