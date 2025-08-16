#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Movie list is created using (Array)
struct Movie {
    char name[30], time[10];
    int total, booked;
}
 movies[3] = {{"Grave of the Fireflies", "3 PM", 5, 0},{"Extinction", "5 PM", 20, 0},{"Interstellar", "8 PM", 15, 0}};

// Bookings is created using (Linked list)
struct Booking {
    int id;
    char customerName[30], movieName[30], movieTime[10];
    struct Book *next;
} *bookingHead = NULL;

// Cancelled tickets is created using (Stack)
struct cancelTicket {
    int id;
    char customerName[30], movieName[30], movieTime[10];
    struct Cancel *next;
}
    *cancelHead = NULL;

// Waiting list is created using (Queue)
struct waitingList {
    char customerName[30], movieName[30], movieTime[10];
    struct Wait *next;
}
   *waitingFront = NULL, *waitingRear = NULL;

int nextID = 1;

void showMovies() {
    for( int i=0;i<3;i++)
        printf("%d. %s - %s (%d/%d)\n", i+1, movies[i].name, movies[i].time, movies[i].booked, movies[i].total);
}

void bookTicket() {
    int choice;
    char name[30];
    showMovies();
    printf("Select: ");
    scanf("%d",&choice);
    choice--;
    if(choice<0 || choice>2)
    return;

    printf("Name: ");
    scanf(" %[^\n]", name);

    if(movies[choice].booked < movies[choice].total) {
        struct Booking*newBooking = malloc(sizeof(*newBooking));
        newBooking->id = nextID++;
        strcpy(newBooking->customerName, name);
        strcpy(newBooking->movieName, movies[choice].name);
        strcpy(newBooking->movieTime, movies[choice].time);
        newBooking->next = bookingHead;
        bookingHead = newBooking;
        movies[choice].booked++;
        printf("Booked! ID: %d\n", newBooking->id);
    } else {
        struct waitingList *newWaiting = malloc(sizeof(*newWaiting));
        strcpy(newWaiting->customerName, name);
        strcpy(newWaiting->movieName, movies[choice].name);
        strcpy(newWaiting->movieTime, movies[choice].time);
        newWaiting->next = NULL;
        if(!waitingRear)
        waitingFront = waitingRear = newWaiting;
        else { waitingRear->next = newWaiting; waitingRear = newWaiting; }
        printf("Full! Added to waiting list.\n");
    }
}
struct waitingEntry{
char customerName[30];
char movieName[30];
char movieTime[10];
struct waitingEntry*nextID;
};

void cancelTicket() {
    int id;
    printf("Cancel ID: ");
    scanf("%d", &id);
    struct Booking *current = bookingHead,
    *previous = NULL;
    while(current && current->id != id)
        {
        previous = current;
        current = current->next;
        }
    if(!current) {
        printf("Not found.\n");
    return;
     }

    if(!previous)
        bookingHead = current->next;
    else
    previous->next = current->next;

    struct cancelTicket *newCancel = malloc(sizeof(*newCancel));
    *newCancel = (struct cancelTicket)
    {current->id,"","","",cancelHead};
    strcpy(newCancel->customerName, current->customerName);
    strcpy(newCancel->movieName, current->movieName);
    strcpy(newCancel->movieTime, current->movieTime);
    cancelHead = newCancel;

    for(int i=0;i<3;i++)
        if(!strcmp(movies[i].name, current->movieName))
            movies[i].booked--;

    free(current);

    if(waitingFront) {
        struct waitingEntry *waitCustomer = waitingFront;
        waitingFront = waitingFront->next;
        if(!waitingFront)
            waitingRear = NULL;

        struct Booking *newBook = malloc(sizeof(*newBook));
        newBook->id = nextID++;
        strcpy(newBook->customerName, waitCustomer->customerName);
        strcpy(newBook->movieName, waitCustomer->movieName);
        strcpy(newBook->movieTime, waitCustomer->movieTime);
        newBook->next = bookingHead;
        bookingHead = newBook;

        for(int i=0;i<3;i++)
            if(!strcmp(movies[i].name, newBook->movieName))
                movies[i].booked++;

        free(waitCustomer);
        printf("Seat given to waiting list.\n");
    }

    printf("Cancelled.\n");
}

void viewCancelled() {
    if(!cancelHead) {
    printf("No cancelled tickets.\n");
    return;
     }
    for(struct cancelTicket *ptr=cancelHead;ptr;ptr=ptr->next)
        printf("ID:%d %s - %s (%s)\n", ptr->id, ptr->customerName, ptr->movieName, ptr->movieTime);
}

void viewWaiting() {
    if(!waitingFront) {
        printf("Waiting list empty.\n");
    return;
    }
    for(struct waitingEntry *ptr=waitingFront;ptr;ptr=ptr->nextID)
        printf("%s - %s (%s)\n", ptr->customerName, ptr->movieName, ptr->movieTime);
}

int main() {
    int choice;
    while(1) {
        printf("\n1.View\n2.Book\n3.Cancel\n4.View Cancelled\n5.View Waiting\n6.Exit\nChoice: ");
        scanf("%d",&choice);
        if(choice==1) showMovies();
        else if(choice==2) bookTicket();
        else if(choice==3) cancelTicket();
        else if(choice==4) viewCancelled();
        else if(choice==5) viewWaiting();
        else break;
    }
    return 0;
}
