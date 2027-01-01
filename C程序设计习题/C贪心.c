#include <stdio.h>
#include <string.h>
// 贪心： 猫石分配
int main(void){
    int n, k;
    scanf("%d %d", &n, &k);
    char s[200005];
    scanf("%s", s);
    long long total_times = 0;
    int i = 0;
    while (i < n) {
        if (s[i] == '0') {
            int j = i;
            while (j < n && s[j] == '0') j++;
            int len = j - i;
            total_times += len / k;
            i = j;
        } else {
            i++;
        }
    }
    long long tomori_zero = (total_times + 1) / 2;
    long long remain = n - total_times * k;
    long long tomori_later = remain / k;
    long long ans = (tomori_zero + tomori_later) * k;
    printf("%lld\n", ans);
    return 0;
}