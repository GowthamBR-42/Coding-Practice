#include<stdio.h>
#include<ctype.h>
#include<string.h>
#define MAX 100
int stack[MAX],top=-1;
char postfix[MAX];
void push(int value)
{
    stack[++top]=value;
}
int pop()
{
    return stack[top--];
}
int evaluate()
{
    int i,a,b;
    for(i=0;postfix[i]!='\0';i++)
    {
        if(isdigit(postfix[i]))
            push(postfix[i]-'0');
        else
        {
            b=pop();
            a=pop();
            switch(postfix[i])
            {
                case '+':
                    push(a+b);
                    break;
                case '-':
                    push(a-b);
                    break;
                case '*':
                    push(a*b);
                    break;
                case '/':
                    if(b==0)
                    {
                        printf("Division by zero error!\n");
                        return 0;
                    }
                    push(a/b);
                    break;
                default:
                    printf("Invalid Operator!\n");
                    return 0;
            }
        }
    }
    return pop();
}
int main()
{
    int ch,result;
    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf("1. Enter Postfix Expression\n");
    printf("2. Display Postfix Expression\n");
    printf("3. Evaluate Postfix Expression\n");
    printf("4. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter Postfix Expression: ");
                scanf("%99s",postfix);
                top=-1;
                break;
            case 2:
                if(postfix[0]=='\0')
                    printf("Enter expression first!\n");
                else
                    printf("Postfix Expression: %s\n",postfix);
                break;
            case 3:
                if(postfix[0]=='\0')
                    printf("Enter expression first!\n");
                else
                {
                    top=-1;
                    result=evaluate();
                    if(top==0)
                        printf("Evaluation Result: %d\n",result);
                    else
                        printf("Invalid Postfix Expression!\n");
                }
                break;
            case 4:
                printf("Exiting Calculator...\n");
                break;
            default:
                printf("Invalid Choice!\n");
        }
    }while(ch!=4);
    return 0;
}
