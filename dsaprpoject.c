#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// --------------------------- EVENT STRUCT ----------------------------
struct Event {
    int eid;
    char name[50];
    int totalSeats;
    int bookedSeats[50];  // store seat numbers
    int seatCount;
    struct Event* next;   // linked list pointer
};

struct Event* eventHead = NULL;

// ------------------------------ ADD EVENT -----------------------------
void addEvent(int id, char name[], int totalSeats) {
    struct Event* newEvent = (struct Event*)malloc(sizeof(struct Event));
    
    newEvent->eid = id;
    strcpy(newEvent->name, name);
    newEvent->totalSeats = totalSeats;
    newEvent->seatCount = 0;
    newEvent->next = NULL;

    if (eventHead == NULL) {
        eventHead = newEvent;
    } else {
        struct Event* temp = eventHead;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newEvent;
    }
}

// -------------------------- SEARCH EVENT ------------------------------
struct Event* searchEvent(int id) {
    struct Event* temp = eventHead;
    while (temp != NULL) {
        if (temp->eid == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// ------------------------------ SORT ----------------------------------
void sortSeats(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
}

// ------------------------------- QUEUE --------------------------------
int queue[MAX], front = -1, rear = -1;

void enqueue(int seat) {
    if (rear == MAX - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = seat;
}

int dequeue() {
    if (front == -1) return -1;

    int seat = queue[front];
    if (front >= rear)
        front = rear = -1;
    else
        front++;

    return seat;
}

// ------------------------------- STACK --------------------------------
int stack[MAX], top = -1;

void push(int seat) {
    if (top == MAX - 1) return;
    stack[++top] = seat;
}

int pop() {
    if (top == -1) return -1;
    return stack[top--];
}

// -------------------------- BOOK TICKET --------------------------------
void bookTicket(int eventID) {
    struct Event* ev = searchEvent(eventID);

    if (!ev) {
        printf("Event not found!\n");
        return;
    }

    if (ev->seatCount >= ev->totalSeats) {
        printf("All seats booked!\n");
        return;
    }

    int seat = ev->seatCount + 1;

    enqueue(seat);
    push(seat);

    ev->bookedSeats[ev->seatCount++] = seat;

    sortSeats(ev->bookedSeats, ev->seatCount);

    printf("Ticket booked! Seat number: %d\n", seat);
}

// ------------------------ CANCEL TICKET ---------------------------------
void cancelTicket() {
    int seat = pop();

    if (seat == -1) {
        printf("No tickets to cancel!\n");
        return;
    }

    printf("Cancelled Ticket Seat: %d\n", seat);
}

// ------------------------- DISPLAY EVENT -------------------------------
void displayEvent(int id) {
    struct Event* ev = searchEvent(id);

    if (!ev) {
        printf("Event not found!\n");
        return;
    }

    printf("\nEvent ID: %d\n", ev->eid);
    printf("Name: %s\n", ev->name);
    printf("Total Seats: %d\n", ev->totalSeats);
    printf("Booked Seats: ");

    for (int i = 0; i < ev->seatCount; i++)
        printf("%d ", ev->bookedSeats[i]);

    printf("\n");
}

// ------------------------------- MAIN ----------------------------------
int main() {
    // Adding sample events
    addEvent(101, "Music Concert", 5);
    addEvent(202, "Tech Expo", 10);

    int choice, id;

    while (1) {
        printf("\n===== Event Ticketing System =====\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Show Event Details\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Event ID: ");
                scanf("%d", &id);
                bookTicket(id);
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                printf("Enter Event ID: ");
                scanf("%d", &id);
                displayEvent(id);
                break;

            case 4:
                printf("Exiting...");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}