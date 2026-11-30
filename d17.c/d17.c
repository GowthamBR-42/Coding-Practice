#include <stdio.h>
#include <stdlib.h>
#define T 3
typedef struct BTreeNode
{
    int keys[2*T-1];
    struct BTreeNode *child[2*T];
    int n;
    int leaf;
} BTreeNode;
BTreeNode *root=NULL;
BTreeNode *createNode(int leaf)
{
    BTreeNode *node;
    int i;
    node=(BTreeNode*)malloc(sizeof(BTreeNode));
    if(node==NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->leaf=leaf;
    node->n=0;
    for(i=0;i<2*T;i++)
        node->child[i]=NULL;
    return node;
}
BTreeNode *search(BTreeNode *node,int key)
{
    int i=0;
    if(node==NULL)
        return NULL;
    while(i<node->n && key>node->keys[i])
        i++;
    if(i<node->n && key==node->keys[i])
        return node;
    if(node->leaf)
        return NULL;
    return search(node->child[i],key);
}
void splitChild(BTreeNode *parent,int i)
{
    int j;
    BTreeNode *y=parent->child[i];
    BTreeNode *z=createNode(y->leaf);
    z->n=T-1;
    for(j=0;j<T-1;j++)
        z->keys[j]=y->keys[j+T];
    if(!y->leaf)
    {
        for(j=0;j<T;j++)
            z->child[j]=y->child[j+T];
    }
    y->n=T-1;
    for(j=parent->n;j>=i+1;j--)
        parent->child[j+1]=parent->child[j];
    parent->child[i+1]=z;
    for(j=parent->n-1;j>=i;j--)
        parent->keys[j+1]=parent->keys[j];
    parent->keys[i]=y->keys[T-1];
    parent->n++;
}
void insertNonFull(BTreeNode *node,int key)
{
    int i=node->n-1;
    if(node->leaf)
    {
        while(i>=0 && key<node->keys[i])
        {
            node->keys[i+1]=node->keys[i];
            i--;
        }
        node->keys[i+1]=key;
        node->n++;
    }
    else
    {
        while(i>=0 && key<node->keys[i])
            i--;
        i++;
        if(node->child[i]->n==2*T-1)
        {
            splitChild(node,i);
            if(key>node->keys[i])
                i++;
        }
        insertNonFull(node->child[i],key);
    }
}
void insert(int key)
{
    BTreeNode *newRoot;
    if(root==NULL)
    {
        root=createNode(1);
        root->keys[0]=key;
        root->n=1;
        return;
    }
    if(root->n==2*T-1)
    {
        newRoot=createNode(0);
        newRoot->child[0]=root;
        splitChild(newRoot,0);
        if(key>newRoot->keys[0])
            insertNonFull(newRoot->child[1],key);
        else
            insertNonFull(newRoot->child[0],key);
        root=newRoot;
    }
    else
        insertNonFull(root,key);
}
void display(BTreeNode *node)
{
    int i;
    if(node==NULL)
        return;
    for(i=0;i<node->n;i++)
    {
        if(!node->leaf)
            display(node->child[i]);
        printf("%d ",node->keys[i]);
    }
    if(!node->leaf)
        display(node->child[i]);
}
int main()
{
    int choice,id;
    BTreeNode *result;
    do
    {
        printf("\n--- LIBRARY BOOK MANAGEMENT SYSTEM ---\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Display All Books\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                printf("Enter Book ID: ");
                scanf("%d",&id);
                if(id<=0)
                {
                    printf("Invalid Book ID\n");
                    break;
                }
                if(search(root,id)!=NULL)
                {
                    printf("Book ID already exists\n");
                    break;
                }
                insert(id);
                printf("Book added successfully\n");
                break;
            case 2:
                printf("Enter Book ID to search: ");
                scanf("%d",&id);
                result=search(root,id);
                if(result!=NULL)
                    printf("Book ID %d found in library\n",id);
                else
                    printf("Book not found\n");
                break;
            case 3:
                if(root==NULL)
                    printf("No books available\n");
                else
                {
                    printf("Book IDs in sorted order:\n");
                    display(root);
                    printf("\n");
                }
                break;
            case 4:
                printf("Exiting Library Management System\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    }while(choice!=4);
    return 0;
}
