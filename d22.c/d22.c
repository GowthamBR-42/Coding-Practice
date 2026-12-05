#include<stdio.h>
#define MAX 20
int a[MAX][MAX],s[MAX][3];
int r,c,k=0;
void readMatrix()
{
    int i,j;
    printf("Enter number of rows and columns: ");
    scanf("%d%d",&r,&c);
    printf("Enter matrix elements:\n");
    for(i=0;i<r;i++)
        for(j=0;j<c;j++)
            scanf("%d",&a[i][j]);
    printf("\nMatrix created successfully!\n");
}
void displayMatrix()
{
    int i,j;
    if(r==0 || c==0)
    {
        printf("\nEnter matrix first!\n");
        return;
    }
    printf("\nOriginal Matrix:\n");
    for(i=0;i<r;i++)
    {
        for(j=0;j<c;j++)
            printf("%d\t",a[i][j]);
        printf("\n");
    }
}
void convertSparse()
{
    int i,j;
    if(r==0 || c==0)
    {
        printf("\nEnter matrix first!\n");
        return;
    }
    k=1;
    for(i=0;i<r;i++)
    {
        for(j=0;j<c;j++)
        {
            if(a[i][j]!=0)
            {
                s[k][0]=i;
                s[k][1]=j;
                s[k][2]=a[i][j];
                k++;
            }
        }
    }
    s[0][0]=r;
    s[0][1]=c;
    s[0][2]=k-1;
    printf("\nSparse Matrix Converted Successfully!\n");
}
void displaySparse()
{
    int i;
    if(k==0)
    {
        printf("\nConvert matrix first!\n");
        return;
    }
    printf("\nRow\tColumn\tValue\n");
    for(i=0;i<k;i++)
        printf("%d\t%d\t%d\n",s[i][0],s[i][1],s[i][2]);
}
void countNonZero()
{
    int i,j,count=0;
    if(r==0 || c==0)
    {
        printf("\nEnter matrix first!\n");
        return;
    }
    for(i=0;i<r;i++)
        for(j=0;j<c;j++)
            if(a[i][j]!=0)
                count++;
    printf("\nNon-Zero Elements: %d\n",count);
}
int main()
{
    int ch;
    printf("\n===== ELECTRICITY DATA MANAGEMENT =====\n");
    printf("1. Enter Matrix\n");
    printf("2. Display Original Matrix\n");
    printf("3. Convert to Sparse Matrix\n");
    printf("4. Display Sparse Matrix\n");
    printf("5. Count Non-Zero Elements\n");
    printf("6. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                readMatrix();
                break;
            case 2:
                displayMatrix();
                break;
            case 3:
                convertSparse();
                break;
            case 4:
                displaySparse();
                break;
            case 5:
                countNonZero();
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
