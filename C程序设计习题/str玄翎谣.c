#include<stdio.h>
#include<string.h>

char t[10010];
int p[10010];

int palindromic_substring_cnt(char *s){
    // 回文子串计数
    while (scanf("%s", s) != EOF) {
        int n = strlen(s);
        int m = 0;
        t[m++] = '#';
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

// 恺撒加密(字符右移3位)
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
  int ch1, ch2;
  char s[101] = {0};
  while((ch1 = getchar()) != EOF && ch1 != '\t'){
    if((ch1 >= 'a') && (ch1 <= 'w')){
      ch2 = ch1 + 3;
    }else if((ch1 >= 'x') && (ch1 <= 'z')){
      ch2 = ch1 + 'a' - 'x';
    }else{
      ch2 = ch1;
    }
    putchar(ch2);
  }
  printf("\n");
  return 0;
}

