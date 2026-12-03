#include <stdio.h>
#define MAX 50
struct Ticket
{
    int id;
    int priority;
    char issue[50];
};
struct Ticket q[MAX];
int n=0;
void addTicket()
{
    int i;
    struct Ticket temp;
    if(n==MAX)
    {
        printf("Ticket Queue is Full\n");
        return;
    }
    printf("Enter Ticket ID: ");
    scanf("%d",&temp.id);
    for(i=0;i<n;i++)
    {
        if(q[i].id==temp.id)
        {
            printf("Ticket ID already exists\n");
            return;
        }
    }
    printf("Enter Issue Description: ");
    scanf(" %49[^\n]",temp.issue);
    printf("Enter Priority (1-Critical, 2-High, 3-Medium, 4-Low): ");
    scanf("%d",&temp.priority);
    if(temp.priority<1 || temp.priority>4)
    {
        printf("Invalid Priority\n");
        return;
    }
    i=n-1;
    while(i>=0 && q[i].priority>temp.priority)
    {
        q[i+1]=q[i];
        i--;
    }
    q[i+1]=temp;
    n++;
    printf("Support Ticket Added Successfully\n");
}
void processTicket()
{
    int i;
    if(n==0)
    {
        printf("No Pending Tickets\n");
        return;
    }
    printf("\nProcessing Ticket\n");
    printf("Ticket ID: %d\n",q[0].id);
    printf("Issue: %s\n",q[0].issue);
    printf("Priority: %d\n",q[0].priority);
    for(i=0;i<n-1;i++)
        q[i]=q[i+1];
    n--;
    printf("Ticket Resolved Successfully\n");
}
void displayTickets()
{
    int i;
    if(n==0)
    {
        printf("No Tickets Available\n");
        return;
    }
    printf("\n--- PENDING SUPPORT TICKETS ---\n");
    printf("ID\tPriority\tIssue\n");
    for(i=0;i<n;i++)
        printf("%d\t%d\t\t%s\n",q[i].id,q[i].priority,q[i].issue);
}
void searchTicket()
{
    int id,i,found=0;
    printf("Enter Ticket ID to Search: ");
    scanf("%d",&id);
    for(i=0;i<n;i++)
    {
        if(q[i].id==id)
        {
            printf("\nTicket Found!\n");
            printf("Ticket ID: %d\n",q[i].id);
            printf("Issue: %s\n",q[i].issue);
            printf("Priority: %d\n",q[i].priority);
            found=1;
            break;
        }
    }
    if(!found)
        printf("Ticket Not Found\n");
}
void countTickets()
{
    printf("Total Pending Tickets: %d\n",n);
}
int main()
{
    int choice;
    printf("\n--- IT HELP DESK SUPPORT SYSTEM ---\n");
    printf("1. Add Support Ticket\n");
    printf("2. Process Highest Priority Ticket\n");
    printf("3. Display Pending Tickets\n");
    printf("4. Search Ticket\n");
    printf("5. Count Pending Tickets\n");
    printf("6. Exit\n");
    do
    {
        printf("Enter Your Choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                addTicket();
                break;
            case 2:
                processTicket();
                break;
            case 3:
                displayTickets();
                break;
            case 4:
                searchTicket();
                break;
            case 5:
                countTickets();
                break;
            case 6:
                printf("Exiting Help Desk System...\n");
                break;
            default:
                printf("Invalid Choice\n");
        }
    }while(choice!=6);
    return 0;
}
