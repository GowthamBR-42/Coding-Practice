#include<stdio.h>
#include<ctype.h>
#include<string.h>
#define MAX 100
char stack[MAX],infix[MAX],postfix[MAX];
int top=-1;
void push(char ch)
{
    stack[++top]=ch;
}
char pop()
{
    return stack[top--];
}
int precedence(char ch)
{
    if(ch=='^')
        return 3;
    if(ch=='*' || ch=='/')
        return 2;
    if(ch=='+' || ch=='-')
        return 1;
    return 0;
}
void convert()
{
    int i,k=0;
    char ch;
    top=-1;
    for(i=0;infix[i]!='\0';i++)
    {
        ch=infix[i];
        if(isalnum(ch))
            postfix[k++]=ch;
        else if(ch=='(')
            push(ch);
        else if(ch==')')
        {
            while(top!=-1 && stack[top]!='(')
                postfix[k++]=pop();
            if(top!=-1)
                pop();
        }
        else
        {
            while(top!=-1 && stack[top]!='(' &&
                 (precedence(stack[top])>precedence(ch) ||
                 (precedence(stack[top])==precedence(ch) && ch!='^')))
                postfix[k++]=pop();
            push(ch);
        }
    }
    while(top!=-1)
        postfix[k++]=pop();
    postfix[k]='\0';
    printf("\nPostfix Expression: %s\n",postfix);
}
int main()
{
    int ch;
    printf("\n===== CALCULATOR EXPRESSION CONVERTER =====\n");
    printf("1. Enter Infix Expression\n");
    printf("2. Display Infix Expression\n");
    printf("3. Convert Infix to Postfix\n");
    printf("4. Display Postfix Expression\n");
    printf("5. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter Infix Expression: ");
                scanf("%99s",infix);
                postfix[0]='\0';
                break;
            case 2:
                if(infix[0]=='\0')
                    printf("\nEnter expression first!\n");
                else
                    printf("\nInfix Expression: %s\n",infix);
                break;
            case 3:
                if(infix[0]=='\0')
                    printf("\nEnter expression first!\n");
                else
                    convert();
                break;
            case 4:
                if(postfix[0]=='\0')
                    printf("\nConvert expression first!\n");
                else
                    printf("\nPostfix Expression: %s\n",postfix);
                break;
            case 5:
                printf("\nExiting Calculator Converter...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=5);
    return 0;
}
