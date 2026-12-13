#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 20
#define SEATS 10
#define HASH 101
#define STATIONS 6
struct Bus
{
    int id;
    char name[30];
    char source[30];
    char destination[30];
    int fare;
    int seats[SEATS];
};
struct Passenger
{
    int pnr;
    int busId;
    int seat;
    char name[30];
    int active;
    struct Passenger *next;
};
struct Waiting
{
    int busId;
    char name[30];
    struct Waiting *next;
};
struct Cancel
{
    int pnr;
    int busId;
    int seat;
    char name[30];
};
struct Tree
{
    int id;
    struct Tree *left,*right;
};
struct Bus buses[MAX];
int busCount=0;
int nextPNR=1001;
struct Passenger *passengers=NULL;
struct Waiting *front=NULL,*rear=NULL;
struct Cancel stack[MAX];
int top=-1;
struct Passenger *hashTable[HASH];
char stations[STATIONS][30]={"Madurai","Chennai","Trichy","Coimbatore","Salem","Bangalore"};
int graph[STATIONS][STATIONS]={{0,1,1,0,0,0},{1,0,1,0,1,1},{1,1,0,1,0,0},{0,0,1,0,1,0},{0,1,0,1,0,1},{0,1,0,0,1,0}};
struct Tree *root=NULL;
int findBus(int id)
{
    int i;
    for(i=0;i<busCount;i++)
        if(buses[i].id==id)
            return i;
    return -1;
}
void addBus()
{
    int i,id;
    if(busCount==MAX)
    {
        printf("\nBus limit reached!\n");
        return;
    }
    printf("Enter Bus Number: ");
    scanf("%d",&id);
    if(findBus(id)!=-1)
    {
        printf("Bus already exists!\n");
        return;
    }
    buses[busCount].id=id;
    printf("Enter Bus Name: ");
    scanf("%29s",buses[busCount].name);
    printf("Enter Source: ");
    scanf("%29s",buses[busCount].source);
    printf("Enter Destination: ");
    scanf("%29s",buses[busCount].destination);
    printf("Enter Ticket Fare: ");
    scanf("%d",&buses[busCount].fare);
    if(buses[busCount].fare<=0)
    {
        printf("Invalid fare!\n");
        return;
    }
    for(i=0;i<SEATS;i++)
        buses[busCount].seats[i]=0;
    busCount++;
    printf("\nBus Added Successfully!\n");
}
void displayBuses()
{
    int i,j,count;
    if(busCount==0)
    {
        printf("\nNo buses available!\n");
        return;
    }
    printf("\n========== BUS DETAILS ==========\n");
    for(i=0;i<busCount;i++)
    {
        count=0;
        for(j=0;j<SEATS;j++)
            if(buses[i].seats[j]==0)
                count++;
        printf("\nBus Number: %d\nBus Name: %s\nRoute: %s to %s\nFare: Rs.%d\nAvailable Seats: %d/%d\n",buses[i].id,buses[i].name,buses[i].source,buses[i].destination,buses[i].fare,count,SEATS);
    }
}
void searchBus()
{
    int id,index;
    printf("Enter Bus Number: ");
    scanf("%d",&id);
    index=findBus(id);
    if(index==-1)
    {
        printf("\nBus Not Found!\n");
        return;
    }
    printf("\nBus Found!\nBus Name: %s\nRoute: %s to %s\nFare: Rs.%d\n",buses[index].name,buses[index].source,buses[index].destination,buses[index].fare);
}
void addBST(struct Tree **node,int id)
{
    if(*node==NULL)
    {
        *node=(struct Tree*)malloc(sizeof(struct Tree));
        (*node)->id=id;
        (*node)->left=NULL;
        (*node)->right=NULL;
        return;
    }
    if(id<(*node)->id)
        addBST(&(*node)->left,id);
    else if(id>(*node)->id)
        addBST(&(*node)->right,id);
}
void displayBST(struct Tree *node)
{
    if(node!=NULL)
    {
        displayBST(node->left);
        printf("%d ",node->id);
        displayBST(node->right);
    }
}
void displayBusTree()
{
    if(root==NULL)
    {
        printf("\nNo Bus Records!\n");
        return;
    }
    printf("\nBus Numbers in BST (Sorted):\n");
    displayBST(root);
    printf("\n");
}
int hashFunction(int pnr)
{
    return pnr%HASH;
}
void insertHash(struct Passenger *p)
{
    int index=hashFunction(p->pnr);
    while(hashTable[index]!=NULL)
        index=(index+1)%HASH;
    hashTable[index]=p;
}
struct Passenger* searchHash(int pnr)
{
    int index=hashFunction(pnr),start=index;
    while(hashTable[index]!=NULL)
    {
        if(hashTable[index]->pnr==pnr)
            return hashTable[index];
        index=(index+1)%HASH;
        if(index==start)
            break;
    }
    return NULL;
}
void bookTicket(char name[],int busId)
{
    int index=findBus(busId),i,seat=-1;
    struct Passenger *p;
    struct Waiting *w;
    if(index==-1)
    {
        printf("\nBus Not Found!\n");
        return;
    }
    for(i=0;i<SEATS;i++)
        if(buses[index].seats[i]==0)
        {
            seat=i;
            break;
        }
    if(seat==-1)
    {
        w=(struct Waiting*)malloc(sizeof(struct Waiting));
        if(w==NULL)
        {
            printf("\nMemory allocation failed!\n");
            return;
        }
        w->busId=busId;
        strcpy(w->name,name);
        w->next=NULL;
        if(front==NULL)
            front=rear=w;
        else
        {
            rear->next=w;
            rear=w;
        }
        printf("\nBus Full! Passenger Added to Waiting List.\n");
        return;
    }
    p=(struct Passenger*)malloc(sizeof(struct Passenger));
    if(p==NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }
    p->pnr=nextPNR++;
    p->busId=busId;
    p->seat=seat+1;
    strcpy(p->name,name);
    p->active=1;
    p->next=passengers;
    passengers=p;
    buses[index].seats[seat]=1;
    insertHash(p);
    printf("\nTicket Booked Successfully!\nPassenger Name: %s\nPNR Number: %d\nBus Number: %d\nSeat Number: %d\n",p->name,p->pnr,p->busId,p->seat);
}
void bookPassenger()
{
    char name[30];
    int id;
    printf("Enter Passenger Name: ");
    scanf("%29s",name);
    printf("Enter Bus Number: ");
    scanf("%d",&id);
    bookTicket(name,id);
}
void displayPassengers()
{
    struct Passenger *p=passengers;
    if(p==NULL)
    {
        printf("\nNo Passenger Records!\n");
        return;
    }
    printf("\n========== PASSENGER DETAILS ==========\n");
    while(p!=NULL)
    {
        if(p->active)
            printf("\nName: %s\nPNR: %d\nBus Number: %d\nSeat Number: %d\n",p->name,p->pnr,p->busId,p->seat);
        p=p->next;
    }
}
void searchPNR()
{
    int pnr;
    struct Passenger *p;
    printf("Enter PNR Number: ");
    scanf("%d",&pnr);
    p=searchHash(pnr);
    if(p==NULL)
        printf("\nPNR Not Found!\n");
    else if(!p->active)
        printf("\nThis Ticket Has Been Cancelled!\n");
    else
        printf("\nPassenger Found!\nName: %s\nBus Number: %d\nSeat Number: %d\n",p->name,p->busId,p->seat);
}
void promoteWaiting(int busId)
{
    struct Waiting *temp=front,*prev=NULL;
    while(temp!=NULL)
    {
        if(temp->busId==busId)
        {
            struct Waiting *selected=temp;
            if(prev==NULL)
                front=temp->next;
            else
                prev->next=temp->next;
            if(selected==rear)
                rear=prev;
            bookTicket(selected->name,busId);
            free(selected);
            return;
        }
        prev=temp;
        temp=temp->next;
    }
}
void cancelTicket()
{
    int pnr,index;
    struct Passenger *p;
    printf("Enter PNR Number: ");
    scanf("%d",&pnr);
    p=searchHash(pnr);
    if(p==NULL || !p->active)
    {
        printf("\nInvalid or Already Cancelled Ticket!\n");
        return;
    }
    if(top==MAX-1)
    {
        printf("\nCancellation History Full!\n");
        return;
    }
    index=findBus(p->busId);
    if(index==-1)
        return;
    stack[++top].pnr=p->pnr;
    stack[top].busId=p->busId;
    stack[top].seat=p->seat;
    strcpy(stack[top].name,p->name);
    buses[index].seats[p->seat-1]=0;
    p->active=0;
    printf("\nTicket Cancelled Successfully!\n");
    promoteWaiting(p->busId);
}
void undoCancellation()
{
    struct Cancel c;
    struct Passenger *p;
    int index;
    if(top==-1)
    {
        printf("\nNo Cancellation History!\n");
        return;
    }
    c=stack[top];
    index=findBus(c.busId);
    p=searchHash(c.pnr);
    if(index==-1 || p==NULL)
        return;
    if(buses[index].seats[c.seat-1]==1)
    {
        printf("\nSeat Already Occupied! Cannot Undo.\n");
        return;
    }
    buses[index].seats[c.seat-1]=1;
    p->active=1;
    top--;
    printf("\nCancellation Reversed Successfully!\nRestored PNR: %d\n",c.pnr);
}
void displayWaiting()
{
    struct Waiting *temp=front;
    if(temp==NULL)
    {
        printf("\nWaiting List is Empty!\n");
        return;
    }
    printf("\n========== WAITING LIST ==========\n");
    while(temp!=NULL)
    {
        printf("Passenger: %s | Bus: %d\n",temp->name,temp->busId);
        temp=temp->next;
    }
}
void sortBuses()
{
    int i,j;
    struct Bus temp;
    if(busCount==0)
    {
        printf("\nNo Buses Available!\n");
        return;
    }
    for(i=0;i<busCount-1;i++)
        for(j=0;j<busCount-i-1;j++)
            if(buses[j].fare>buses[j+1].fare)
            {
                temp=buses[j];
                buses[j]=buses[j+1];
                buses[j+1]=temp;
            }
    printf("\nBuses Sorted by Ticket Fare!\n");
    displayBuses();
}
void searchPassenger()
{
    char name[30];
    struct Passenger *p=passengers;
    int found=0;
    printf("Enter Passenger Name: ");
    scanf("%29s",name);
    while(p!=NULL)
    {
        if(strcmp(p->name,name)==0 && p->active)
        {
            printf("\nPassenger Found!\nPNR: %d\nBus Number: %d\nSeat Number: %d\n",p->pnr,p->busId,p->seat);
            found=1;
        }
        p=p->next;
    }
    if(!found)
        printf("\nPassenger Not Found!\n");
}
void displaySeats()
{
    int id,index,i;
    printf("Enter Bus Number: ");
    scanf("%d",&id);
    index=findBus(id);
    if(index==-1)
    {
        printf("\nBus Not Found!\n");
        return;
    }
    printf("\nSeat Availability:\n");
    for(i=0;i<SEATS;i++)
        if(buses[index].seats[i]==0)
            printf("Seat %d - Available\n",i+1);
        else
            printf("Seat %d - Booked\n",i+1);
}
void shortestRoute()
{
    int start,end;
    int visited[STATIONS]={0};
    int distance[STATIONS],parent[STATIONS];
    int queue[STATIONS],f=0,r=0,i,u;
    int path[STATIONS],count=0,current;
    printf("\nAvailable Stations:\n");
    for(i=0;i<STATIONS;i++)
        printf("%d. %s\n",i,stations[i]);
    printf("Enter Starting Station Index: ");
    scanf("%d",&start);
    printf("Enter Destination Station Index: ");
    scanf("%d",&end);
    if(start<0 || start>=STATIONS || end<0 || end>=STATIONS)
    {
        printf("\nInvalid Station!\n");
        return;
    }
    for(i=0;i<STATIONS;i++)
    {
        distance[i]=-1;
        parent[i]=-1;
    }
    visited[start]=1;
    distance[start]=0;
    queue[r++]=start;
    while(f<r)
    {
        u=queue[f++];
        for(i=0;i<STATIONS;i++)
            if(graph[u][i] && !visited[i])
            {
                visited[i]=1;
                distance[i]=distance[u]+1;
                parent[i]=u;
                queue[r++]=i;
            }
    }
    if(distance[end]==-1)
    {
        printf("\nNo Route Available!\n");
        return;
    }
    printf("\nShortest Route: ");
    current=end;
    while(current!=-1)
    {
        path[count++]=current;
        current=parent[current];
    }
    for(i=count-1;i>=0;i--)
    {
        printf("%s",stations[path[i]]);
        if(i>0)
            printf(" -> ");
    }
    printf("\nMinimum Stops: %d\n",distance[end]);
}
void displayGraph()
{
    int i,j;
    printf("\n========== BUS ROUTE NETWORK ==========\n");
    for(i=0;i<STATIONS;i++)
    {
        printf("\n%s connected to: ",stations[i]);
        for(j=0;j<STATIONS;j++)
            if(graph[i][j])
                printf("%s ",stations[j]);
    }
    printf("\n");
}
int main()
{
    int choice,i;
    for(i=0;i<HASH;i++)
        hashTable[i]=NULL;
    do
    {
        printf("\n========================================\n");
        printf("    SMART BUS RESERVATION SYSTEM\n");
        printf("========================================\n");
        printf("1. Add New Bus\n");
        printf("2. Display All Buses\n");
        printf("3. Search Bus\n");
        printf("4. Book Bus Ticket\n");
        printf("5. Cancel Bus Ticket\n");
        printf("6. Display Waiting List\n");
        printf("7. Display Passenger Records\n");
        printf("8. Undo Last Cancellation\n");
        printf("9. Search Ticket Using PNR\n");
        printf("10. Sort Buses by Fare\n");
        printf("11. Find Shortest Bus Route\n");
        printf("12. Display Bus BST\n");
        printf("13. Display Bus Route Network\n");
        printf("14. Display Available Seats\n");
        printf("15. Search Passenger by Name\n");
        printf("16. Exit\n");
        printf("\nEnter Your Choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                addBus();
                if(busCount>0)
                    addBST(&root,buses[busCount-1].id);
                break;
            case 2:
                displayBuses();
                break;
            case 3:
                searchBus();
                break;
            case 4:
                bookPassenger();
                break;
            case 5:
                cancelTicket();
                break;
            case 6:
                displayWaiting();
                break;
            case 7:
                displayPassengers();
                break;
            case 8:
                undoCancellation();
                break;
            case 9:
                searchPNR();
                break;
            case 10:
                sortBuses();
                break;
            case 11:
                shortestRoute();
                break;
            case 12:
                displayBusTree();
                break;
            case 13:
                displayGraph();
                break;
            case 14:
                displaySeats();
                break;
            case 15:
                searchPassenger();
                break;
            case 16:
                printf("\nThank You for Using Our System!\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    }while(choice!=16);
    return 0;
}
