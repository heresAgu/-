

#include<iostream>
#define maxn 1000
#define elemtype int 
#include<bits/stdc++.h>
using namespace std;
struct seqlist{
    int length;
    elemtype a[maxn];
};

typedef struct {   //malloc需要typedef
    int *data;
    int length;

}seqlist2;

void initlist2(seqlist2 *l)   //堆空间开辟顺序表
{
    l = (seqlist2*)malloc(sizeof(seqlist2));
    l->data  = (int*)malloc(sizeof(int )*maxn);
    l->length = 0;

}

void initlist (seqlist *l)
{
    l->length = 0;
    printf("okay\n");
}

void appendlist(seqlist *l,elemtype num)
{
    l->length ++;
    cin>>num;
    l->a[l->length] = num;
}


//遍历
void surflist(seqlist l)
{
    for(int i = 1 ; i <= l.length ; i ++)
    {
        printf("%d ",l.a[i]);
    }
    printf("\n");


}


//插入
void insertlist(seqlist *l , elemtype  pos , elemtype num)
{ cout<<"pos: , num:  "<<endl;

    cin>>pos>>num;
    for(int i = l->length ; i >= pos ; i--)
    {
        l->a[i+1] = l->a[i];
    }
    l->a[pos] = num;
    l->length++;
}


void deletelist(seqlist *l , elemtype  pos)
{
    cout<<"pos:  "<<endl;
    cin>>pos;
    for(int i = pos ; i <= l->length ; i++)
    {
        l->a[i] = l->a[i+1];
    }
    l->length--;

}

void findlist(seqlist *l, int num)
{
    cin>>num; int i = 1;
    while(i <= l->length)
    {
        
    if(l->a[i] == num ) {
        cout<<"pos:"<<i<<endl;
        break;
        }
    i++;
    }
    if(i > l->length) cout<<"no existence"<<endl;



}
int main()
{   elemtype n;
    seqlist n1;
    initlist(&n1);
    for(int i = 0 ; i < 5 ; i ++)
    appendlist(&n1,n);

    surflist(n1);

    int pos , num;
    insertlist(&n1,pos,num);

    surflist(n1);

    deletelist(&n1,pos);

    surflist(n1);

    findlist(&n1,num);
    findlist(&n1,num);
    return 0 ;
}

/*
1 2 3 4 5
3 6
4 
1
10

*/