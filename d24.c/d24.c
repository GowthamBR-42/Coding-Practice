#include<stdio.h>
#include<stdlib.h>
struct Node
{
    int id;
    char name[30];
    struct Node *next;
};
struct Node *head1=NULL,*head2=NULL,*merged=NULL;
struct Node* createList()
{
    struct Node *head=NULL,*temp,*newnode;
    int n,i;
    printf("Enter number of students: ");
    scanf("%d",&n);
    for(i=0;i<n;i++)
    {
        newnode=(struct Node*)malloc(sizeof(struct Node));
        printf("Enter Student ID: ");
        scanf("%d",&newnode->id);
        printf("Enter Student Name: ");
        scanf("%s",newnode->name);
        newnode->next=NULL;
        if(head==NULL)
            head=newnode;
        else
        {
            temp=head;
            while(temp->next!=NULL)
                temp=temp->next;
            temp->next=newnode;
        }
    }
    return head;
}
void display(struct Node *head)
{
    struct Node *temp=head;
    if(head==NULL)
    {
        printf("\nList is empty!\n");
        return;
    }
    printf("\nStudent Records:\n");
    while(temp!=NULL)
    {
        printf("ID: %d  Name: %s\n",temp->id,temp->name);
        temp=temp->next;
    }
}
struct Node* mergeLists(struct Node *a,struct Node *b)
{
    struct Node *head,*temp;
    if(a==NULL)
        return b;
    if(b==NULL)
        return a;
    head=a;
    temp=a;
    while(temp->next!=NULL)
        temp=temp->next;
    temp->next=b;
    return head;
}
int main()
{
    int ch;
    printf("\n===== STUDENT RECORD MANAGEMENT =====\n");
    printf("1. Create First Student List\n");
    printf("2. Create Second Student List\n");
    printf("3. Display First List\n");
    printf("4. Display Second List\n");
    printf("5. Merge Two Lists\n");
    printf("6. Display Merged List\n");
    printf("7. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                head1=createList();
                break;
            case 2:
                head2=createList();
                break;
            case 3:
                display(head1);
                break;
            case 4:
                display(head2);
                break;
            case 5:
                if(merged!=NULL)
                    printf("\nLists already merged!\n");
                else if(head1==NULL && head2==NULL)
                    printf("\nCreate both lists first!\n");
                else
                {
                    merged=mergeLists(head1,head2);
                    printf("\nLists merged successfully!\n");
                }
                break;
            case 6:
                display(merged);
                break;
            case 7:
                printf("\nExiting System...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=7);
    return 0;
}
