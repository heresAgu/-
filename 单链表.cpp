#include<bits/stdc++.h>
using namespace std;
//创建结构体 创建头节点 头插 尾插 遍历 删除第i项 
typedef struct node {
    int data;
    struct node *next;

}Node;

Node* initlist()
{
    
    Node *head = (Node*)malloc(sizeof(Node));
    head->data = 0;
    head-> next = NULL;
    return head;

}




void inserthead(Node *head,int a)
{
    Node *l = (Node*)malloc(sizeof(Node));

    head->next = l;
    l->next = NULL;
    l->data = a;
}


Node* findtail(Node *head)
{
    Node *temp;
    temp = head->next;
    while(temp->next != NULL)
    {
        temp = temp->next;
    }
    return temp;

}


void bianli(Node* head)
{
    Node * temp;
    temp = head->next;
    while(temp != NULL)
    {
        printf("%d",temp->data);
        temp = temp->next;
    }
    printf("\n");


}


int main()
{
    Node *list = initlist();
    inserthead(list,1);
    inserthead(list,2);
    inserthead(list,3);
    inserthead(list,4);
    bianli(list);

    return 0;

}


