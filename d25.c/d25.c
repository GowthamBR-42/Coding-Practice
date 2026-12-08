#include<stdio.h>
int a[50],n;
int getMax()
{
    int i,max=a[0];
    for(i=1;i<n;i++)
        if(a[i]>max)
            max=a[i];
    return max;
}
void radixSort()
{
    int output[50],count[10];
    int i,exp,max;
    max=getMax();
    for(exp=1;max/exp>0;exp*=10)
    {
        for(i=0;i<10;i++)
            count[i]=0;
        for(i=0;i<n;i++)
            count[(a[i]/exp)%10]++;
        for(i=1;i<10;i++)
            count[i]+=count[i-1];
        for(i=n-1;i>=0;i--)
        {
            output[count[(a[i]/exp)%10]-1]=a[i];
            count[(a[i]/exp)%10]--;
        }
        for(i=0;i<n;i++)
            a[i]=output[i];
    }
    printf("\nRoll Numbers Sorted Successfully!\n");
}
void display()
{
    int i;
    printf("\nStudent Roll Numbers:\n");
    for(i=0;i<n;i++)
        printf("%d ",a[i]);
    printf("\n");
}
int main()
{
    int ch,i;
    do
    {
        printf("\n===== STUDENT RECORD SYSTEM =====\n");
        printf("1. Enter Roll Numbers\n");
        printf("2. Display Roll Numbers\n");
        printf("3. Sort Using Radix Sort\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter number of students: ");
                scanf("%d",&n);
                if(n<1 || n>50)
                {
                    printf("Invalid number of students!\n");
                    n=0;
                    break;
                }
                printf("Enter Roll Numbers:\n");
                for(i=0;i<n;i++)
                    scanf("%d",&a[i]);
                break;
            case 2:
                if(n==0)
                    printf("Enter roll numbers first!\n");
                else
                    display();
                break;
            case 3:
                if(n==0)
                    printf("Enter roll numbers first!\n");
                else
                {
                    for(i=0;i<n;i++)
                        if(a[i]<0)
                            break;
                    if(i<n)
                        printf("Only non-negative numbers are allowed!\n");
                    else
                    {
                        radixSort();
                        display();
                    }
                }
                break;
            case 4:
                printf("Exiting System...\n");
                break;
            default:
                printf("Invalid Choice!\n");
        }
    }while(ch!=4);
    return 0;
}
