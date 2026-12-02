#include <stdio.h>
#define MAX 50
int minHeap[MAX],maxHeap[MAX];
int minSize=0,maxSize=0;
void minInsert(int value)
{
    int i=minSize++;
    while(i>0 && value<minHeap[(i-1)/2])
    {
        minHeap[i]=minHeap[(i-1)/2];
        i=(i-1)/2;
    }
    minHeap[i]=value;
}
void maxInsert(int value)
{
    int i=maxSize++;
    while(i>0 && value>maxHeap[(i-1)/2])
    {
        maxHeap[i]=maxHeap[(i-1)/2];
        i=(i-1)/2;
    }
    maxHeap[i]=value;
}
int minDelete()
{
    int root=minHeap[0],last=minHeap[--minSize];
    int i=0,child;
    while(2*i+1<minSize)
    {
        child=2*i+1;
        if(child+1<minSize && minHeap[child+1]<minHeap[child])
            child++;
        if(last<=minHeap[child])
            break;
        minHeap[i]=minHeap[child];
        i=child;
    }
    if(minSize>0)
        minHeap[i]=last;
    return root;
}
int maxDelete()
{
    int root=maxHeap[0],last=maxHeap[--maxSize];
    int i=0,child;
    while(2*i+1<maxSize)
    {
        child=2*i+1;
        if(child+1<maxSize && maxHeap[child+1]>maxHeap[child])
            child++;
        if(last>=maxHeap[child])
            break;
        maxHeap[i]=maxHeap[child];
        i=child;
    }
    if(maxSize>0)
        maxHeap[i]=last;
    return root;
}
void displayMin()
{
    int i;
    if(minSize==0)
    {
        printf("Min Heap is empty\n");
        return;
    }
    printf("Min Heap: ");
    for(i=0;i<minSize;i++)
        printf("%d ",minHeap[i]);
    printf("\n");
}
void displayMax()
{
    int i;
    if(maxSize==0)
    {
        printf("Max Heap is empty\n");
        return;
    }
    printf("Max Heap: ");
    for(i=0;i<maxSize;i++)
        printf("%d ",maxHeap[i]);
    printf("\n");
}
int main()
{
    int choice,value;
    printf("\n--- HOSPITAL EMERGENCY MANAGEMENT ---\n");
    printf("1. Add Patient Priority (Min Heap)\n");
    printf("2. Serve Highest Priority Patient\n");
    printf("3. Display Min Heap\n");
    printf("4. Add Severity Score (Max Heap)\n");
    printf("5. Serve Highest Severity Score\n");
    printf("6. Display Max Heap\n");
    printf("7. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                if(minSize==MAX)
                {
                    printf("Min Heap is full\n");
                    break;
                }
                printf("Enter priority (1-Critical, 2-Moderate, 3-Normal): ");
                scanf("%d",&value);
                if(value<1 || value>3)
                    printf("Invalid priority\n");
                else
                {
                    minInsert(value);
                    printf("Patient priority added successfully\n");
                }
                break;
            case 2:
                if(minSize==0)
                    printf("No patients waiting\n");
                else
                    printf("Next patient priority: %d\n",minDelete());
                break;
            case 3:
                displayMin();
                break;
            case 4:
                if(maxSize==MAX)
                {
                    printf("Max Heap is full\n");
                    break;
                }
                printf("Enter patient severity score (1-100): ");
                scanf("%d",&value);
                if(value<1 || value>100)
                    printf("Invalid severity score\n");
                else
                {
                    maxInsert(value);
                    printf("Severity score added successfully\n");
                }
                break;
            case 5:
                if(maxSize==0)
                    printf("No severity records available\n");
                else
                    printf("Highest severity score: %d\n",maxDelete());
                break;
            case 6:
                displayMax();
                break;
            case 7:
                printf("Exiting Hospital Management System\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    }while(choice!=7);
    return 0;
}
