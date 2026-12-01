#include <stdio.h>
#include <stdlib.h>
#define ORDER 4
typedef struct BPlusNode
{
    int keys[ORDER];
    int n;
    int leaf;
    struct BPlusNode *child[ORDER+1];
    struct BPlusNode *next;
} BPlusNode;
BPlusNode *root=NULL;
BPlusNode *createNode(int leaf)
{
    int i;
    BPlusNode *node=(BPlusNode*)malloc(sizeof(BPlusNode));
    if(node==NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node->n=0;
    node->leaf=leaf;
    node->next=NULL;
    for(i=0;i<=ORDER;i++)
        node->child[i]=NULL;
    return node;
}
BPlusNode *findLeaf(int key)
{
    BPlusNode *node=root;
    int i;
    while(node!=NULL && !node->leaf)
    {
        i=0;
        while(i<node->n && key>=node->keys[i])
            i++;
        node=node->child[i];
    }
    return node;
}
int search(int key)
{
    BPlusNode *node=findLeaf(key);
    int i;
    if(node==NULL)
        return 0;
    for(i=0;i<node->n;i++)
    {
        if(node->keys[i]==key)
            return 1;
    }
    return 0;
}
BPlusNode *insertRecursive(BPlusNode *node,int key,int *split,int *newKey)
{
    int i,j,mid;
    BPlusNode *right,*result;
    if(node->leaf)
    {
        i=node->n-1;
        while(i>=0 && node->keys[i]>key)
        {
            node->keys[i+1]=node->keys[i];
            i--;
        }
        node->keys[i+1]=key;
        node->n++;
        if(node->n<ORDER)
        {
            *split=0;
            return node;
        }
        right=createNode(1);
        mid=ORDER/2;
        right->n=ORDER-mid;
        for(i=0;i<right->n;i++)
            right->keys[i]=node->keys[mid+i];
        node->n=mid;
        right->next=node->next;
        node->next=right;
        *newKey=right->keys[0];
        *split=1;
        return right;
    }
    i=0;
    while(i<node->n && key>=node->keys[i])
        i++;
    result=insertRecursive(node->child[i],key,split,newKey);
    if(!*split)
        return node;
    for(j=node->n;j>i;j--)
        node->keys[j]=node->keys[j-1];
    for(j=node->n+1;j>i+1;j--)
        node->child[j]=node->child[j-1];
    node->keys[i]=*newKey;
    node->child[i+1]=result;
    node->n++;
    if(node->n<ORDER)
    {
        *split=0;
        return node;
    }
    right=createNode(0);
    mid=ORDER/2;
    *newKey=node->keys[mid];
    right->n=ORDER-mid-1;
    for(i=0;i<right->n;i++)
        right->keys[i]=node->keys[mid+1+i];
    for(i=0;i<=right->n;i++)
        right->child[i]=node->child[mid+1+i];
    node->n=mid;
    *split=1;
    return right;
}
void insert(int key)
{
    int split=0,newKey=0;
    BPlusNode *right,*newRoot;
    if(root==NULL)
    {
        root=createNode(1);
        root->keys[0]=key;
        root->n=1;
        return;
    }
    if(search(key))
    {
        printf("Account ID already exists\n");
        return;
    }
    right=insertRecursive(root,key,&split,&newKey);
    if(split)
    {
        newRoot=createNode(0);
        newRoot->keys[0]=newKey;
        newRoot->child[0]=root;
        newRoot->child[1]=right;
        newRoot->n=1;
        root=newRoot;
    }
}
void display()
{
    BPlusNode *node=root;
    int i;
    if(root==NULL)
    {
        printf("No account records available\n");
        return;
    }
    while(!node->leaf)
        node=node->child[0];
    printf("\nAccount IDs in sorted order:\n");
    while(node!=NULL)
    {
        for(i=0;i<node->n;i++)
            printf("%d ",node->keys[i]);
        node=node->next;
    }
    printf("\n");
}
void rangeSearch(int low,int high)
{
    BPlusNode *node;
    int i,found=0;
    if(low>high)
    {
        printf("Invalid range\n");
        return;
    }
    node=findLeaf(low);
    while(node!=NULL)
    {
        for(i=0;i<node->n;i++)
        {
            if(node->keys[i]>=low && node->keys[i]<=high)
            {
                printf("%d ",node->keys[i]);
                found=1;
            }
            if(node->keys[i]>high)
            {
                if(!found)
                    printf("No accounts found in this range");
                printf("\n");
                return;
            }
        }
        node=node->next;
    }
    if(!found)
        printf("No accounts found in this range");
    printf("\n");
}
void minimum()
{
    BPlusNode *node=root;
    if(node==NULL)
    {
        printf("No accounts available\n");
        return;
    }
    while(!node->leaf)
        node=node->child[0];
    printf("Minimum Account ID: %d\n",node->keys[0]);
}
void maximum()
{
    BPlusNode *node=root;
    if(node==NULL)
    {
        printf("No accounts available\n");
        return;
    }
    while(!node->leaf)
        node=node->child[node->n];
    while(node->next!=NULL)
        node=node->next;
    printf("Maximum Account ID: %d\n",node->keys[node->n-1]);
}
int countAccounts()
{
    BPlusNode *node=root;
    int count=0,i;
    if(node==NULL)
        return 0;
    while(!node->leaf)
        node=node->child[0];
    while(node!=NULL)
    {
        for(i=0;i<node->n;i++)
            count++;
        node=node->next;
    }
    return count;
}
int main()
{
    int choice,id,low,high;
    printf("\n--- BANK ACCOUNT MANAGEMENT SYSTEM ---\n");
    printf("1. Insert New Account\n");
    printf("2. Search Account\n");
    printf("3. Display All Accounts\n");
    printf("4. Range Search\n");
    printf("5. Minimum Account ID\n");
    printf("6. Maximum Account ID\n");
    printf("7. Count Total Accounts\n");
    printf("8. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                printf("Enter Account ID: ");
                scanf("%d",&id);
                if(id<=0)
                    printf("Invalid Account ID\n");
                else if(search(id))
                    printf("Account ID already exists\n");
                else
                {
                    insert(id);
                    printf("Account inserted successfully\n");
                }
                break;
            case 2:
                printf("Enter Account ID to search: ");
                scanf("%d",&id);
                if(search(id))
                    printf("Account found successfully\n");
                else
                    printf("Account not found\n");
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Enter starting Account ID: ");
                scanf("%d",&low);
                printf("Enter ending Account ID: ");
                scanf("%d",&high);
                printf("Accounts in the given range:\n");
                rangeSearch(low,high);
                break;
            case 5:
                minimum();
                break;
            case 6:
                maximum();
                break;
            case 7:
                printf("Total Accounts: %d\n",countAccounts());
                break;
            case 8:
                printf("Exiting Bank Management System\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    }while(choice!=8);
    return 0;
}
