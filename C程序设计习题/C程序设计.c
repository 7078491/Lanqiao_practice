#include <stdio.h>

// int main(void){
//     int x, N, r, count = 0;
//     // 读取预定数和最大输入次数
//     scanf("%d%d", &r, &N);
//     while (count < N){
//         scanf("%d", &x);
//         count++;
//         if (x < 0){
//             printf("Game Over\n");
//             return 0;
//         }
//         if (x < r){
//             printf("Too small\n");
//         }else if (x > r){
//             printf("Too big\n");
//         }else if (x == r && count == 1){
//             printf("Bingo!\n");
//             return 0;
//         }else if (x == r && count <= 3){
//             printf("Lucky You!\n");
//             return 0;
//         }else if (x == r){
//             printf("Good Guess!\n");
//             return 0;
//         }
//     }
//     printf("Game Over\n");
//     return 0;
// }

int main(){
    int N, row;
    char c;
    scanf("%d %c", &N, &c);
    // a/b四舍五入: (a + b/2) / b
    row = (N + 1) / 2;
    for (int i = 0; i < row; i++){
        for (int j = 0; j < N; j++){
            printf("%c", c);
        }
        printf("\n");
    }
    return 0;
}

int main(void){
    int n, i, m = 0;
    int a[1000];
    scanf("%d", &n);
    for(i=0;i<n;i++){
        scanf("%d", &a[i]);
    }
    quickSort(a, 0, n-1);
    for(i=0;i<n;i++){
        if(i == 0 || a[i] != a[m-1]){
            a[m] = a[i];
            m++;
        }
    }
    printf("%d\n", m);
    for(i=0;i<m;i++){
        if(i == 0){
            printf("%d", a[i]);
        }else{
            printf(" %d", a[i]);
        }
    }
    return 0;
}

// 二分查找
/* 以下函数中, len是序列(数组)长度, x是要查找的元素值, 函数返回x的下标, 若未找到x则返回-1 */
int BSearch(int array[], int len, int x){
    int low, high, mid;
    low = 0;
    high = len - 1;
    while(low <= high){
        mid = (low + high) / 2;
        if(array[mid] == x) return mid;
        else if(array[mid] > x) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

int peach(){
    int n, d = 1;
    scanf("%d", &n);
    while(n > 1){
        d = (d + 1) * 2;   // 逆推：前一天 = (今天剩 + 1) * 2
        n -= 1;            // 往前推一天
    }
    printf("%d", d);
    return 0;
}

// 倒序查找指定字符
int main(void){
    char c, s[81];
    int i, len = 0;
    scanf("%c", &c);
    getchar();
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF && len < 80) {
        s[len++] = (char)ch;
    }
    s[len] = '\0';          // 手动补字符串结束符
    for(i=len-1;i>=0;i--){
        if(c == s[i]){
            printf("index = %d\n", i);
            return 0;
        }
    }
    printf("Not Found\n");
    return 0;
}

#include <ctype.h>
// 一个合法的身份证号码由17位地区、日期编号和顺序编号加1位校验码组成。校验码的计算规则如下：
// 首先对前17位数字加权求和，权重分配为：{7，9，10，5，8，4，2，1，6，3，7，9，10，5，8，4，2}；
// 然后将计算的和对11取模得到值Z；最后按照以下关系对应Z值与校验码M的值：

int main(void){
    int weight[17] = {7,9,10,5,8,4,2,1,6,3,7,9,10,5,8,4,2};
    char M[11] = {'1','0','X','9','8','7','6','5','4','3','2'};
    char code[19];
    int n, i, j, all_ok = 1;
    scanf("%d", &n);
    for(i=0;i<n;i++){
        scanf("%s", code);
        int valid = 1;
        int sum = 0;
        for(j=0;j<17;j++){
            // 合法性检查，前17位均数字
            if(!isdigit((unsigned char)code[j])){
                valid = 0;
                break;
            }
            // 加权求和
            sum += (code[j] - '0') * weight[j];
        }
        if(valid){
            int Z = sum % 11;
            if (code[17] != M[Z]){
                valid = 0;
            }
        }
        if(!valid){
            printf("%s\n", code);
            all_ok = 0;
            }
        }
    if(all_ok){
        printf("All passed\n");
    }
    return 0;
}

// 生成顺时针螺旋方阵
int main(void) {
    int n;
    scanf("%d", &n);
    int a[20][20] = {0};
    // 方向：下、左、上、右（从右上角出发顺时针）
    int dr[4] = {1, 0, -1, 0};
    int dc[4] = {0, -1, 0, 1};
    int r = 0, c = n - 1;   // 起点：右上角
    int dir = 0;            // 初始方向：下
    for (int num = 1; num <= n * n; num++) {
        a[r][c] = num;
        int nr = r + dr[dir];
        int nc = c + dc[dir];
        // 越界或已填 → 右转
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || a[nr][nc] != 0) {
            dir = (dir + 1) % 4;
            nr = r + dr[dir];
            nc = c + dc[dir];
        }
        r = nr;
        c = nc;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }
    return 0;
}

// 判断输入的字符串是否为回文串
int main(){
    int re_str = 1;
    char s[81];
    int ch, len = 0;
    while((ch = getchar()) != '\n' && ch != EOF && len < 80){
        s[len++] = (char)ch;
    }
    s[len] = '\0';
    int j = len - 1;
    int i = 0;
    while(i<j){
        if(s[i]!=s[j]){
            re_str = 0;
            break;
        }
        i++;
        j--;
    }
    printf("%s\n", s);
    if(!re_str){
        printf("No\n");
    }else{
        printf("Yes\n");
    }
    return 0;
}

// 指针与字符串应用
#include <stdio.h>
#include <string.h>

int main() {
    int n;
    scanf("%d", &n);
    getchar(); // 吸收 scanf 留在缓冲区的回车符
    // 1. 直接开一个二维字符数组，100 行，每行 100 个字符（防溢出）
    char s[105][100]; 
    // 2. 开一个指针数组，用来把每一行的首地址存起来
    char *passwords[105];
    // 第一步：读取并存储所有密码
    for (int i = 0; i < n; i++) {
        // 让指针数组的第 i 个元素，指向二维数组的第 i 行
        passwords[i] = s[i]; 
        // 使用 fgets 安全读取一整行
        fgets(passwords[i], 100, stdin);
        // 去掉 fgets 读入的换行符
        int len = strlen(passwords[i]);
        if (len > 0 && passwords[i][len - 1] == '\n') {
            passwords[i][len - 1] = '\0';
        }
    }
    // 第二步：遍历指针数组，逐个处理密码
    for (int i = 0; i < n; i++) {
        char *p = passwords[i]; // 用临时指针去遍历
        // 1. 判断长度
        int len = strlen(p);
        if (len < 6) {
            printf("Your password is tai duan le.\n");
            continue; 
        }
        int has_char = 0; 
        int has_num = 0;  
        int is_valid = 1; 
        // 2. 指针遍历字符串
        while (*p != '\0') {
            if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')) {
                has_char = 1;
            } 
            else if (*p >= '0' && *p <= '9') {
                has_num = 1;
            } 
            else if (*p == '.') {
                // 小数点合法
            } 
            else {
                is_valid = 0;
                break; 
            }
            p++; 
        }
        // 3. 输出判断结果
        if (!is_valid) {
            printf("Your password is tai luan le.\n");
        } 
        else if (!has_num) {
            printf("Your password needs shu zi.\n");
        } 
        else if (!has_char) {
            printf("Your password needs zi mu.\n");
        } 
        else {
            printf("Your password is wan mei.\n");
        }
    }
    return 0;
}


# include<stdio.h>
// h 初始高度. n 反弹次数. sum,height是外部变量，最终高度和运动路程
void Height_sum(long long h, int n, double *sum, double *height){
    if(n <= 0){
        *sum = 0.0;
        *height = (double)h;
        return;
    }
    // 空中运动距离: 
    // 第1次 h0, 第2次 h0 + h0 第3次 h0 + h0 / 2
    // 第n次 h0 + h0/(2)^(n-1)
    double cur_h = (double)h;
    double total = 0.0;
    for(int i=1;i<=n;i++){
        total += cur_h;
        cur_h /= 2.0;
        if(i<n){
            // 有反弹的要加两次
            total += cur_h;
        }
    }
    *sum = total;
    *height = cur_h;
}

int main(void){
    long long h0;
    int n;
    double sum = 0.0, height = 0.0;
    scanf("%lld%lld", &h0, &n);
    Height_sum(h0, n, &sum, &height);
    printf("%.1lf %.1lf\n", sum, height);
    return 0;
}

// n位水仙数
int water_check(int num, int cnt){
    int sum = 0, dig, s0;
    int temp = num;
    if(cnt < 3 || cnt > 7) return 0;
    while(temp){
        dig = temp % 10;
        s0 = 1;
        for(int i = 0; i < cnt; i++){
            s0 *= dig;
        }
        sum += s0;
        temp /= 10;
    }
    if(sum == num){
        return 1;
    }else{
        return 0;
    }
}

#include <stdio.h>

void factorize(long long n, long long Pn[], int Kn[], int *m){
    // 数组存储质因数分解结果
    long long i;
    *m = 0;
    for(i=2;i<=n/i;i++){
        if(n % i == 0){
            Pn[*m] = i;
            Kn[*m] = 0;
            while(n % i == 0){
                Kn[*m]++;
                n /= i;
            }
            (*m)++; // 当前质因数种数+1
        }
    }
    if(n > 1){
        Pn[*m] = n;
        Kn[*m] = 1;
        (*m)++;
    }
}

int main(void){
    long long n;
    scanf("%lld", &n);
    if(n==1){
        printf("1=1\n");
        return 0;
    }
    long long Pn[100] = {0};
    int Kn[100] = {0};
    int m = 0, end = 0;
    factorize(n, Pn, Kn, &m);
    printf("%lld=", n);
    for(int i = 0;i < m; i++){
        if(Kn[i] == 1){
            printf("%lld", Pn[i]);
        }else{
            printf("%lld^%d", Pn[i], Kn[i]);
        }
        if(i == m-1) end = 1;
        if(!end) printf("*");
        else printf("\n");
    }
    return 0;
}