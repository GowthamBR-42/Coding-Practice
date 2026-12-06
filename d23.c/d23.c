#include<stdio.h>
#include<stdlib.h>
struct Node
{
    int coeff;
    int exp;
    struct Node *next;
};
struct Node *p1=NULL,*p2=NULL,*result=NULL;
struct Node* createPolynomial()
{
    struct Node *head=NULL,*temp,*newnode;
    int n,i;
    printf("Enter number of terms: ");
    scanf("%d",&n);
    for(i=0;i<n;i++)
    {
        newnode=(struct Node*)malloc(sizeof(struct Node));
        printf("Enter coefficient and exponent: ");
        scanf("%d%d",&newnode->coeff,&newnode->exp);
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
        printf("Polynomial is empty!\n");
        return;
    }
    while(temp!=NULL)
    {
        printf("%dx^%d",temp->coeff,temp->exp);
        if(temp->next!=NULL)
            printf(" + ");
        temp=temp->next;
    }
    printf("\n");
}
struct Node* addPolynomial(struct Node *a,struct Node *b)
{
    struct Node *head=NULL,*temp,*newnode;
    while(a!=NULL && b!=NULL)
    {
        newnode=(struct Node*)malloc(sizeof(struct Node));
        if(a->exp==b->exp)
        {
            newnode->coeff=a->coeff+b->coeff;
            newnode->exp=a->exp;
            a=a->next;
            b=b->next;
        }
        else if(a->exp>b->exp)
        {
            newnode->coeff=a->coeff;
            newnode->exp=a->exp;
            a=a->next;
        }
        else
        {
            newnode->coeff=b->coeff;
            newnode->exp=b->exp;
            b=b->next;
        }
        newnode->next=NULL;
        if(newnode->coeff!=0)
        {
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
        else
            free(newnode);
    }
    while(a!=NULL || b!=NULL)
    {
        newnode=(struct Node*)malloc(sizeof(struct Node));
        if(a!=NULL)
        {
            newnode->coeff=a->coeff;
            newnode->exp=a->exp;
            a=a->next;
        }
        else
        {
            newnode->coeff=b->coeff;
            newnode->exp=b->exp;
            b=b->next;
        }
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
int main()
{
    int ch;
    printf("\n===== ENGINEERING COST CALCULATION =====\n");
    printf("1. Create First Polynomial\n");
    printf("2. Create Second Polynomial\n");
    printf("3. Display First Polynomial\n");
    printf("4. Display Second Polynomial\n");
    printf("5. Add Two Polynomials\n");
    printf("6. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                p1=createPolynomial();
                break;
            case 2:
                p2=createPolynomial();
                break;
            case 3:
                display(p1);
                break;
            case 4:
                display(p2);
                break;
            case 5:
                if(p1==NULL || p2==NULL)
                    printf("\nCreate both polynomials first!\n");
                else
                {
                    result=addPolynomial(p1,p2);
                    printf("\nFirst Polynomial: ");
                    display(p1);
                    printf("Second Polynomial: ");
                    display(p2);
                    printf("Resultant Polynomial: ");
                    display(result);
                }
                break;
            case 6:
                printf("\nExiting System...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=6);
    return 0;
}
