#include <stdio.h>
#include <string.h>

// 回文子串计数

char t[10010];
int p[10010];

int main(void){
    char s[5005];
    while (scanf("%s", s) != EOF) {
        int n = strlen(s);
        int m = 0;
        t[m++] = '#';
        // 插入分隔符，统一奇偶为奇数
        for (int i = 0; i < n; i++) {
            t[m++] = s[i];
            t[m++] = '#';
        }
        int center = 0, right = 0;
        long long ans = 0;
        for (int i = 0; i < m; i++) {
            p[i] = 0;
            if (i < right)
                p[i] = (right - i < p[2 * center - i]) ? (right - i) : p[2 * center - i];
            while (i - p[i] - 1 >= 0 && i + p[i] + 1 < m && t[i - p[i] - 1] == t[i + p[i] + 1])
                p[i]++;
            if (i + p[i] > right) {
                center = i;
                right = i + p[i];
            }
            ans += (p[i] + 1) / 2;
        }
        printf("%lld\n", ans);
    }
    return 0;
}