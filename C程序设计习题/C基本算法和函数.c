#include <stdio.h>

int gcd1(int m, int n){
    // 递归实现的辗转相除求最大公约数
    if(m % n == 0){
        return n;
    }else{
        return gcd1(n, m % n);
    }
}

int gcd2(int m, int n){
    int temp;
    while (n) {
        temp = m % n;
        m = n;
        n = temp;
    }
    return m;
}

#include <stdlib.h>

// 求最大公约数
int gcd(int m, int n){
    // 加上绝对值，防止负数干扰
    m = abs(m);
    n = abs(n);
    int temp;
    while (n) {
        temp = m % n;
        m = n;
        n = temp;
    }
    return m;
}

// 求最小公倍数
// 返回值改为 long long，防止两个大 int 乘积溢出
long long lcm(int m, int n){
    if(m == 0 || n == 0){
        return 0;
    }
    // 先除后乘，防止溢出
    return (long long)(m / gcd(m, n)) * n; 
}

// a/b四舍五入: (a + b/2) / b

// 推算输入的M是否属于素数(质数)
int IsPrime(int num){
    // 素数推定
    int is_prime = 1;
    if (num <= 1){
        is_prime = 0;
    }
    for (int i = 2; i <= num / i; i++){
        if (num % i == 0){
            is_prime = 0;
            break;
        }
    }
    return is_prime;
}

// 输出杨辉三角
int main(){
    int n, i, j, a[10][10] = {0};
    scanf("%d", &n);
    for(i=0;i<n;i++){
        // 杨辉三角
        a[i][0] = 1;
        a[i][i] = 1;
        for(j=1;j<i;j++){
            a[i][j] = a[i-1][j-1] + a[i-1][j];
        }
    }
    for(i=0;i<n;i++){
        // 每行输出n-1-i个空格
        for(int k = 0; k < n - 1 - i; k++) printf(" ");
        for(int j = 0; j <= i; j++){
            printf("%4d", a[i][j]);
        }
        printf("\n");
    }
    return 0;
}

// 字符指针+递归实现逆序输出字符串
void reverse_str(char *p)
{
    if(*p) // p 未指向 '\0'
    {
        reverse_str(p+1);
        putchar(*p);
    }
}

// 二分查找
int Bsearch(int *p, int n, int x){
    // 用二分法实现查找数组元素x
    // 已知数组p顺序排好.(可以结合排序算法使用)
    int *l = p, *r = p + n - 1;
    while(l <= r){
        int *mid = l + (r - l) / 2;
        if(*mid == x){
            // 1.找到返回;2.中间小目标在右;3.类似,目标在左
            return mid - p;
        }else if(*mid < x){
            l = mid + 1;
        }else if(*mid > x){
            r = mid - 1;
        }
    }
    return -1;
}

// 基本排序算法
// 选择排序
void selection_sort(double a[], int n){
    int i, index;
    double temp;
    // 这里n表示从头数起的第n个元素
    for(i = 0; i < n-1; i++){
        // 寻找最小下标
        index = i;
        for(int j = i+1; j < n; j++){
            if(a[j]<a[index]){
                index = j;
            }
        }
        // 交换位置
        temp = a[i];
        a[i] = a[index];
        a[index] = temp;
    }
    for(i = n-1; i >= 0; i--){
        // 顺便输出
        if(i == n-1){
            printf("%lf", a[i]);
        }else{
            printf(" %lf", a[i]);
        }
    }
    return;
}

// 插入排序
void insertion_sort(double *Xn, int n){
    if(n > 10) return;
    int i, j;
    double key;
    for(i=1;i<n;i++){
        // Xn[i] == *(Xn + i)
        key = Xn[i];
        j = i - 1;
        while(j >= 0 && key < Xn[j]){
            Xn[j+1] = Xn[j];
            j--;
        }
        Xn[j+1] = key;
    }
}

//快速排序标准实现.
int partition(int a[], int low, int high){
    int pivot = a[low];
    int i = low, j = high;
    while(i < j){
        while(i < j && a[j] >= pivot) j--;
        a[i] = a[j];
        while(i < j && a[i] <= pivot) i++;
        a[j] = a[i];
    }
    a[i] = pivot;
    return i;
}

void quickSort(int a[], int low, int high){
    if(low < high){
        int p = partition(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}