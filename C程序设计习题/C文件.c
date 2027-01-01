#include<stdio.h>
#include<stdlib.h>

void Decrypt(FILE *dst, FILE *src){
    // 密码转译
    // src = in, dst = out
    const char cipher[] = "XSAOMYCJERFNIGBTZQHUDPKVWL";
    const char plain[]  = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char map[128];
    int i, ch;
    for (i = 0; i < 128; i++) {
        map[i] = (char)i;
    }
    for (i = 0; i < 26; i++) {
        map[(unsigned char)cipher[i]] = plain[i];
        map[(unsigned char)(cipher[i] - 'A' + 'a')] = plain[i] - 'A' + 'a';
    }
    while ((ch = fgetc(src)) != EOF) {
        if ((unsigned char)ch < 128) {
            // 符合条件的英文字符映射
            fputc(map[(unsigned char)ch], dst);
        } else {
            // 原样输出
            fputc(ch, dst);
        }
    }
}

// 读文件，批量求和
void BatchAdd(FILE *in, FILE *out){
    // 输入输出文件
    // in读加数，将和写入out
    double a, b, sum;
    while(fscanf(in, "%lf %lf", &a, &b) == 2){
        sum = a + b;
        fprintf(out, "%.2lf\n", sum);
    }
}

// 素数文件求均值
int IsPrime(int num){
    int i;
    if(num < 2) return 0;
    else if(num == 2) return 1;
    for(i=2;i<=num/i;i++){
        if(num % i == 0) return 0;
    }
    return 1;
}

int main(void){
    FILE *fp  = fopen("in.txt", "r");
    FILE *out = fopen("out.txt", "w");
    int cnt = 0, num, sum = 0;
    double aver;
    while(fscanf(fp, "%d", &num) == 1){
        if(IsPrime(num)){
            sum += num;
            cnt++;
        }
    }
    if(cnt != 0)
        aver = sum / (double)cnt;
    else
        aver = 0.0;
    fprintf(out, "%.2lf ", aver);
    return 0;
}

// 机密文件识别
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void secret_check(FILE *fp){
    char buf[1024];
    int has_secret = 0;
    while(fgets(buf, sizeof(buf), fp) != NULL){
        if(strstr(buf, "secret") != NULL){
            printf("%s", buf);
            // buf自带换行
            has_secret = 1;
        }
    }
    if(has_secret) return;
    printf("No secret\n");
    return;
}

int main(void){
    FILE *fp = fopen("in.txt", "r");
    secret_check(fp);
    // 关闭文件，释放资源
    fclose(fp);
    return 0;
}

// 图书借阅
#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];    // 书号
    char name[20];  // 书名
    char press[20]; // 出版社
    int status;     // 1未借出, 0已借出
};

int main(void){
    FILE *in = fopen("in.txt", "r");
    FILE *out = fopen("out.txt", "w");
    if (in == NULL || out == NULL) {
        // 打开文件失败，直接退出
        return 1;
    }
    int n, i;
    struct Book books[10];
    char target[20]; // 目标书号
    fscanf(in, "%d", &n); // 书总数
    for (i = 0; i < n; i++) {
        fscanf(in, "%s %s %s %d",
               books[i].id,
               books[i].name,
               books[i].press,
               &books[i].status);
    }
    fscanf(in, "%s", target);
    for (i = 0; i < n; i++) {
        if (strcmp(books[i].name, target) == 0 && books[i].status == 1) {
            books[i].status = 0;
            break;
        }
    }
    fprintf(out, "%d\n", n);
    for (i = 0; i < n; i++) {
        fprintf(out, "%s %s %s %d\n",
                books[i].id,
                books[i].name,
                books[i].press,
                books[i].status);
    }
    fclose(in);
    fclose(out);
    return 0;
}