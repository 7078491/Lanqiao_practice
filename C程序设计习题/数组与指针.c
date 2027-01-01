#include <stdio.h>

int *p;  // 全局指针

int main() {
    int a[6] = {134, 234, 334, 434, 534, 634};
    
    printf("===== 原始数组 =====\n");
    for(int i = 0; i < 6; i++) {
        printf("a[%d] = %d\n", i, a[i]);
    }
    
    printf("\n===== 指针操作过程 =====\n");
    for(int i = 0; i < 6; i++) {
        p = &a[i];                    // p指向a[i]
        printf("p指向a[%d]，地址=%p，值=%d\n", i, (void*)p, *p);
        *p += 1;                      // 将a[i]的值+1
        printf("修改后：a[%d] = %d\n", i, a[i]);
        printf("-------------------\n");
    }
    
    printf("\n===== 循环结束后 =====\n");
    // 此时p仍然指向最后一个元素a[5]
    printf("*p = %d (这是a[5]修改后的值)\n", *p);
    printf("a[5] = %d\n", a[5]);
    
    // 验证所有元素都被修改了
    printf("\n===== 最终数组 =====\n");
    for(int i = 0; i < 6; i++) {
        printf("a[%d] = %d\n", i, a[i]);
    }
    
    return 0;
}