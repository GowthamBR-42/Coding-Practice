#include<stdio.h>
#define MAX 50
int a[MAX],n=0;
void quickSort(int low,int high)
{
    int pivot,i,j,temp;
    if(low<high)
    {
        pivot=a[high];
        i=low-1;
        for(j=low;j<high;j++)
        {
            if(a[j]<=pivot)
            {
                i++;
                temp=a[i];
                a[i]=a[j];
                a[j]=temp;
            }
        }
        temp=a[i+1];
        a[i+1]=a[high];
        a[high]=temp;
        quickSort(low,i);
        quickSort(i+2,high);
    }
}
void display()
{
    int i;
    if(n==0)
    {
        printf("\nEnter salaries first!\n");
        return;
    }
    printf("\nEmployee Salaries:\n");
    for(i=0;i<n;i++)
        printf("%d ",a[i]);
    printf("\n");
}
int main()
{
    int ch,i;
    printf("\n===== EMPLOYEE SALARY MANAGEMENT =====\n");
    printf("1. Enter Employee Salaries\n");
    printf("2. Display Salaries\n");
    printf("3. Sort Salaries Using Quick Sort\n");
    printf("4. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter number of employees: ");
                scanf("%d",&n);
                if(n<1 || n>MAX)
                {
                    printf("Invalid number of employees!\n");
                    n=0;
                    break;
                }
                printf("Enter Salaries:\n");
                for(i=0;i<n;i++)
                    scanf("%d",&a[i]);
                break;
            case 2:
                display();
                break;
            case 3:
                if(n==0)
                    printf("\nEnter salaries first!\n");
                else
                {
                    quickSort(0,n-1);
                    printf("\nSalaries Sorted Successfully!\n");
                    display();
                }
                break;
            case 4:
                printf("\nExiting System...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=4);
    return 0;
}
