// #include<iostream>
// #include<stdlib.h>
// using namespace std;
// typedef struct tree {
//     int data;
//     struct tree *lchild;
//     struct tree *rchild;
// }tree;

// tree* inittree(int num)
// {
//     tree* root = (tree*)malloc(sizeof(tree)) ;
//     root->data = num;
//     root->rchild =NULL;
//     root->lchild = NULL;

//     return root;
// }

// void insert_rchild(tree* l ,int num)
// {
//     tree* m = (tree*)malloc(sizeof(tree)) ;
//     l->rchild = m;
//     m->data = num;
//     m->rchild = NULL;
//     m->lchild = NULL; 
// }


// void insert_lchild(tree* l ,int num)
// {
//     tree* m = (tree*)malloc(sizeof(tree)) ;
//     l->lchild = m;
//     m->data = num;
//     m->rchild = NULL;
//     m->lchild = NULL; 
// }


// void bianli(tree *l)
// {
//     if(tree* l == NULL)
//     return ;
//     else {
//         bianli(l->lchild);
//         printf("%d",l->data);
//         bianli(l->rchild);
//     }

// }


// int main()
// {
//     return 0;
// }


#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

// 二叉树节点结构
typedef struct TreeNode
{
    ElemType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
} TreeNode;

// 用一级指针表示二叉树
typedef TreeNode* BiTree;

// 用于创建二叉树的先序序列，#表示空节点
char str[] = "ABDH#K###E##CFI###G#J##";
int idx = 0;

// 不使用二级指针，通过返回值传递新创建的节点指针
BiTree createTree()
{
    ElemType ch;
    ch = str[idx++];  // 取当前字符并移动索引
    
    if (ch == '#')    // 如果是#，返回空指针
    {
        return NULL;
    }
    else              // 否则创建节点
    {
        // 为当前节点分配内存
        BiTree node = (BiTree)malloc(sizeof(TreeNode));
        node->data = ch;
        
        // 递归创建左子树，并将返回的指针赋值给左孩子
        node->lchild = createTree();
        // 递归创建右子树，并将返回的指针赋值给右孩子
        node->rchild = createTree();
        
        // 返回当前创建的节点指针
        return node;
    }
}

// 前序遍历
void preOrder(BiTree T)
{
    if (T == NULL)
        return;
    printf("%c ", T->data);
    preOrder(T->lchild);
    preOrder(T->rchild);
}

// 中序遍历
void inOrder(BiTree T)
{
    if (T == NULL)
        return;
    inOrder(T->lchild);
    printf("%c ", T->data);
    inOrder(T->rchild);
}

// 后序遍历
void postOrder(BiTree T)
{
    if (T == NULL)
        return;
    postOrder(T->lchild);
    postOrder(T->rchild);
    printf("%c ", T->data);
}

int main()
{
    // 直接通过函数返回值获取根节点指针，无需二级指针
    BiTree T = createTree();
    
    printf("前序遍历: ");
    preOrder(T);
    printf("\n");
    
    printf("中序遍历: ");
    inOrder(T);
    printf("\n");
    
    printf("后序遍历: ");
    postOrder(T);
    printf("\n");
    
    return 0;
}
