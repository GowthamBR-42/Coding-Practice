#include<stdio.h>
#define MAX 5
int deque[MAX];
int front=-1,rear=-1;
int isFull()
{
    return (front==0 && rear==MAX-1) || (front==rear+1);
}
int isEmpty()
{
    return front==-1;
}
void insertFront()
{
    int id;
    if(isFull())
    {
        printf("\nCoach is Full!\n");
        return;
    }
    printf("Enter Passenger ID: ");
    scanf("%d",&id);
    if(isEmpty())
        front=rear=0;
    else if(front==0)
        front=MAX-1;
    else
        front--;
    deque[front]=id;
    printf("\nPassenger Added at Front Successfully!\n");
}
void insertRear()
{
    int id;
    if(isFull())
    {
        printf("\nCoach is Full!\n");
        return;
    }
    printf("Enter Passenger ID: ");
    scanf("%d",&id);
    if(isEmpty())
        front=rear=0;
    else if(rear==MAX-1)
        rear=0;
    else
        rear++;
    deque[rear]=id;
    printf("\nPassenger Added at Rear Successfully!\n");
}
void deleteFront()
{
    if(isEmpty())
    {
        printf("\nNo Passengers Available!\n");
        return;
    }
    printf("\nPassenger Removed: %d\n",deque[front]);
    if(front==rear)
        front=rear=-1;
    else if(front==MAX-1)
        front=0;
    else
        front++;
}
void deleteRear()
{
    if(isEmpty())
    {
        printf("\nNo Passengers Available!\n");
        return;
    }
    printf("\nPassenger Removed: %d\n",deque[rear]);
    if(front==rear)
        front=rear=-1;
    else if(rear==0)
        rear=MAX-1;
    else
        rear--;
}
void display()
{
    int i;
    if(isEmpty())
    {
        printf("\nCoach is Empty!\n");
        return;
    }
    printf("\nPassenger IDs:\n");
    i=front;
    while(1)
    {
        printf("%d ",deque[i]);
        if(i==rear)
            break;
        i=(i+1)%MAX;
    }
    printf("\n");
}
void viewEnds()
{
    if(isEmpty())
        printf("\nCoach is Empty!\n");
    else
    {
        printf("\nFront Passenger: %d\n",deque[front]);
        printf("Rear Passenger: %d\n",deque[rear]);
    }
}
void countPassengers()
{
    int count;
    if(isEmpty())
        count=0;
    else if(rear>=front)
        count=rear-front+1;
    else
        count=MAX-front+rear+1;
    printf("\nTotal Passengers: %d\n",count);
}
int main()
{
    int ch;
    printf("\n===== TRAIN COACH MANAGEMENT =====\n");
    printf("1. Add Passenger at Front\n");
    printf("2. Add Passenger at Rear\n");
    printf("3. Remove Passenger from Front\n");
    printf("4. Remove Passenger from Rear\n");
    printf("5. Display Passengers\n");
    printf("6. View Front and Rear Passengers\n");
    printf("7. Count Passengers\n");
    printf("8. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insertFront();
                break;
            case 2:
                insertRear();
                break;
            case 3:
                deleteFront();
                break;
            case 4:
                deleteRear();
                break;
            case 5:
                display();
                break;
            case 6:
                viewEnds();
                break;
            case 7:
                countPassengers();
                break;
            case 8:
                printf("\nExiting System...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=8);
    return 0;
}
