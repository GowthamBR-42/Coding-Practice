#include<stdio.h>
#include<string.h>
#define MAX 5
struct Passenger
{
    int id;
    char name[30];
};
struct Passenger q[MAX];
int front=-1,rear=-1;
void addPassenger()
{
    struct Passenger p;
    if((rear+1)%MAX==front)
    {
        printf("\nBoarding queue is full!\n");
        return;
    }
    printf("Enter Passenger ID: ");
    scanf("%d",&p.id);
    printf("Enter Passenger Name: ");
    scanf("%s",p.name);
    if(front==-1)
        front=0;
    rear=(rear+1)%MAX;
    q[rear]=p;
    printf("\nPassenger added successfully!\n");
}
void boardPassenger()
{
    if(front==-1)
    {
        printf("\nNo passengers waiting!\n");
        return;
    }
    printf("\nBoarding Passenger: %s (ID: %d)\n",q[front].name,q[front].id);
    if(front==rear)
        front=rear=-1;
    else
        front=(front+1)%MAX;
}
void display()
{
    int i;
    if(front==-1)
    {
        printf("\nNo passengers in queue!\n");
        return;
    }
    printf("\nWaiting Passengers:\n");
    i=front;
    while(1)
    {
        printf("ID: %d  Name: %s\n",q[i].id,q[i].name);
        if(i==rear)
            break;
        i=(i+1)%MAX;
    }
}
void status()
{
    if(front==-1)
        printf("\nQueue is Empty!\n");
    else if((rear+1)%MAX==front)
        printf("\nQueue is Full!\n");
    else
        printf("\nQueue has available space!\n");
}
void countPassengers()
{
    int count;
    if(front==-1)
        count=0;
    else if(rear>=front)
        count=rear-front+1;
    else
        count=MAX-front+rear+1;
    printf("\nTotal Waiting Passengers: %d\n",count);
}
int main()
{
    int ch;
    printf("\n===== AIRPORT BOARDING QUEUE =====\n");
    printf("1. Add Passenger\n");
    printf("2. Board Passenger\n");
    printf("3. Display Waiting Passengers\n");
    printf("4. Check Queue Status\n");
    printf("5. Count Waiting Passengers\n");
    printf("6. Exit\n");
    do
    {
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                addPassenger();
                break;
            case 2:
                boardPassenger();
                break;
            case 3:
                display();
                break;
            case 4:
                status();
                break;
            case 5:
                countPassengers();
                break;
            case 6:
                printf("\nExiting Boarding System...\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(ch!=6);
    return 0;
}
