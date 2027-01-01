/*
结构体与链表
*/
#include<stdio.h>
#include<stdlib.h>
struct stud_node {
    int              num;      /*学号*/
    char             name[20]; /*姓名*/
    int              score;    /*成绩*/
    struct stud_node *next;    /*指向下个结点的指针*/
};
struct stud_node *head, *tail;
void input(){
    struct stud_node *p;
    // 带*是结构体指针
    int num;
    head = tail = NULL;
    // 尾插法生成链表.上面两个全局变量的指针
    while(scanf("%d", &num) == 1 && num != 0){
        // 指针 = (类型 *)malloc(字节数);
        p = (struct stud_node *)malloc(sizeof(struct stud_node));
        p->num = num;
        scanf("%s %d", p->name, &p->score);
        p->next = NULL;
        if(head == NULL){
            head = tail = p;
            // 第一个结点
        }else{
            // 接到尾部，更新尾指针
            tail->next = p;
            tail = p;
        }
    }
}

// 约瑟夫环问题
struct Node
{
    int data;
    struct Node *next;
};

//循环链表尾部添加新元素
void Append (struct Node **pla, int x);
//显示循环链表内容
void Display (struct Node *la);
//销毁循环链表
void Destroy (struct Node **pla);

int main ()
{
    struct Node *la1 = NULL;
    int  n, m, i;
    scanf ("%d%d", &n, &m);
    for (i = 1; i<=n; ++i)
        Append (&la1, i);
    Display (la1);
    Destroy (&la1);
    return 0;
}

void Display (struct Node *la)
{
    if (la != NULL)
    {
        struct Node *p;
        p = la->next;
        printf ("%4d", p->data);
        p = p->next;
        while (p != la->next)
        {
            printf ("%4d", p->data);
            p = p->next;
        }
        printf("\n");
    }
}

void Destroy (struct Node **pla)
{
    struct Node *p, *la;
    la = *pla;
    if (la == NULL)
        return;
    while (la->next != la)
    {
        p = la->next;
        la->next = p->next;
        free (p);
    }
    free (la);
    *pla = NULL;
}

struct ListNode {
    int num;
    struct ListNode *next;
};

struct ListNode* list_reverse(struct ListNode* head){
    // 传入链表头指针，将链表逆序后返回新头
    struct ListNode *prev, *pcur, *pext;
    // 反转的头，正处理的节点，防断节点
    prev = NULL;
    pcur = head;
    while(pcur != NULL){
        // 先存节点，反转指针，指针前移
        pext = pcur->next;
        pcur->next = prev;
        prev = pcur;
        pcur = pext;
    }
    return prev;
}

// 用三个指针：
//     prev：已反转部分的头（初始 NULL）
//     pcur：当前正在处理的结点（初始 head）
//     pext：保存 cur->next，防止断链
// 每步做四件事：
//     pext = pcur->pext; 先保存下一个
//     pcur->next = prev; 当前结点指向前一个（反转）
//     prev = pcur; 前一个指针前移
//     pcur = pext; 当前指针前移
// 循环到 pcur == NULL，最后 prev 就是新头。

void input(){
    struct stud_node *p;
    // 带*是结构体指针
    int num;
    head = tail = NULL;
    // 尾插法生成链表.上面两个全局变量的指针
    while(scanf("%d", &num) == 1 && num != 0){
        // 指针 = (类型 *)malloc(字节数);
        p = (struct stud_node *)malloc(sizeof(struct stud_node));
        p->num = num;
        scanf("%s %d", p->name, &p->score);
        p->next = NULL;
        if(head == NULL){
            head = tail = p;
            // 第一个结点
        }else{
            // 接到尾部，更新尾指针
            tail->next = p;
            tail = p;
        }
    }
}

// 
#include<stdio.h>
#include<stdlib.h>

struct time{
    int h, m, s;
};

int toSec(struct time t) {
    return t.h * 3600 + t.m * 60 + t.s;
}

struct Item{
    int id;
    int sec;
}arr[1000];

void insertion_sort(struct Item arr[], int n){
    int i, j;
    struct Item key;
    for(i=1;i<n;i++){
        key = arr[i];
        j = i - 1;
        while(j >= 0 && (arr[j].sec < key.sec ||
                          (arr[j].sec == key.sec && 
                            arr[j].id > key.id))){
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int main(void){
    int n, m, i, id;
    int total[1000] = {0};
    struct time t1, t2;
    scanf("%d %d", &n, &m);
    for(i=0;i<m;i++){
        scanf("%d %d:%d:%d %d:%d:%d", &id, 
            &t1.h, &t1.m, &t1.s,
            &t2.h, &t2.m, &t2.s);
        total[id] += toSec(t2) - toSec(t1);
    }
    for (i=0;i<n;i++) {
        arr[i].id = i;
        arr[i].sec = total[i];
    }
    insertion_sort(arr, n);
    for(i=0;i<n;i++){
        int h = arr[i].sec / 3600;
        int mm = (arr[i].sec % 3600) / 60;
        int ss = arr[i].sec % 60;
        printf("%03d %02d:%02d:%02d\n", arr[i].id, h, mm, ss);
    }
    return 0;
}

struct ListNode{
    int data;
    struct ListNode *next;
};

int main(void){
    int k, i;
    scanf("%d", &k);
    for(i=0;i<k;i++){
        struct ListNode *head = NULL, *p, *q;
        // 头插法建立链表
        int x;
        while(scanf("%d", &x) == 1 && x != -1){
            p = (struct ListNode*)malloc(sizeof(struct ListNode));
            p->data = x;
            p->next = head;
            head = p;
        }
        p = head;
        while(p != NULL){
            printf("%d ", p->data);
            p = p->next;
        }
        printf("\n");
        p = head;
        while(p != NULL){
            q = p;
            p = p->next;
            free(q);
        }
    }
    return 0;
}

// 结构体数组筛选并排序输出
#include <stdio.h>
#include <stdlib.h> // 带速排qsort()
#include <string.h>

#define MaxN 100005
// hh, hl, ll, lh
// 圣人 > 君子 > 愚人 > 小人

enum rank{
    SAINT = 1,    // 第一类：才德全尽
    GENTLEMAN,    // 第二类：德胜才
    FOOL,         // 第三类：才德兼亡但德胜才
    VILLAIN       // 第四类：才胜德
};

struct student{
    char id[9];
    int de_score;
    int ca_score;
    int score;
    enum rank type;
}stu[MaxN];

// 调用qsort比较，先定义比较函数. qsort调用时强制转换类型.
int cmp(const void *a, const void *b){
    const struct student *x = (const struct student *)a;
    const struct student *y = (const struct student *)b;
    if(x->type != y->type)
        return x->type - y->type; // 类别升序
    if(x->score != y->score)
        return y->score - x->score; // 总分降序
    if(x->de_score != y->de_score)
        return y->de_score - x->de_score; // 德分降序
    return strcmp(x->id, y->id); // 准考证号升序
    
}

int main(void){
    int n, l, h, m = 0;
    scanf("%d %d %d", &n, &l, &h);
    // n: 人数 l: 最低分准 h: 优选线. m: 达标人数
    struct student *p;
    int i, de, cai;
    char id[9];
    for(i=0;i<n;i++){
        scanf("%s %d %d", id, &de, &cai);
        if(de < l || cai < l) continue; // 一项不达标淘汰
        p = &stu[m];
        strcpy(p->id, id);
        p->de_score = de;
        p->ca_score = cai;
        p->score = de + cai;
        if(de >= h && cai >= h) p->type = SAINT;
        else if(de >= h && cai < h) p->type = GENTLEMAN;
        else if(de < h && cai < h && de >= cai) p->type = FOOL;
        else p->type = VILLAIN;
        m++;
    }
    qsort(stu, m, sizeof(struct student), cmp);
    printf("%d\n", m);
    for(i=0;i<m;i++){
        printf("%s %d %d\n", stu[i].id, stu[i].de_score, stu[i].ca_score);
    }
    return 0;
}
