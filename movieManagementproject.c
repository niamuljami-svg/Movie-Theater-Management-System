#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Customer {
    int id;
    char name[50];
    struct Customer* next;
};

struct Customer* head = NULL;



struct Movie {
    int id;
    char name[50];
    int seats;
    struct Movie* left;
    struct Movie* right;
};

struct Movie* root = NULL;



struct Booking {
    int bookingID;
    int customerID;
    int movieID;
    int tickets;
    struct Booking* next;
};

struct Booking* front = NULL;
struct Booking* rear = NULL;



struct Undo {
    int movieID;
    int tickets;
    int bookingID;
    struct Undo* next;
};

struct Undo* top = NULL;

int bookingCount = 1;



void addCustomer() {

    struct Customer* newNode = malloc(sizeof(struct Customer));

    printf("Enter Customer ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);

    newNode->next = head;
    head = newNode;

    printf("Customer Added!\n");
}



void displayCustomers() {

    struct Customer* temp = head;

    while (temp != NULL) {

        printf("%d - %s\n", temp->id, temp->name);

        temp = temp->next;
    }
}



void deleteCustomer() {

    int id;

    printf("Enter Customer ID: ");
    scanf("%d", &id);

    struct Customer* temp = head;
    struct Customer* prev = NULL;

    while (temp != NULL && temp->id != id) {

        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Customer Not Found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("Customer Deleted!\n");
}



struct Movie* addMovie(struct Movie* root, int id,
                       char name[], int seats) {

    if (root == NULL) {

        struct Movie* newNode = malloc(sizeof(struct Movie));

        newNode->id = id;
        strcpy(newNode->name, name);
        newNode->seats = seats;

        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (id < root->id)
        root->left = addMovie(root->left, id, name, seats);

    else if (id > root->id)
        root->right = addMovie(root->right, id, name, seats);

    else
        printf("Movie ID Already Exists!\n");

    return root;
}



struct Movie* searchMovie(struct Movie* root, int id) {

    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return searchMovie(root->left, id);

    return searchMovie(root->right, id);
}



void displayMovies(struct Movie* root) {

    if (root == NULL)
        return;

    displayMovies(root->left);

    printf("%d - %s - Seats: %d\n",
           root->id, root->name, root->seats);

    displayMovies(root->right);
}



void bookTicket() {

    int cid, mid, tickets;

    printf("Enter Customer ID: ");
    scanf("%d", &cid);

    struct Customer* c = head;

    while (c != NULL && c->id != cid)
        c = c->next;

    if (c == NULL) {
        printf("Customer Not Found!\n");
        return;
    }

    printf("Enter Movie ID: ");
    scanf("%d", &mid);

    struct Movie* m = searchMovie(root, mid);

    if (m == NULL) {
        printf("Movie Not Found!\n");
        return;
    }

    printf("Enter Number of Tickets: ");
    scanf("%d", &tickets);

    if (tickets <= 0) {
        printf("Invalid Ticket Quantity!\n");
        return;
    }

    struct Booking* newNode = malloc(sizeof(struct Booking));

    newNode->bookingID = bookingCount++;
    newNode->customerID = cid;
    newNode->movieID = mid;
    newNode->tickets = tickets;
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }

    printf("Booking Added to Queue!\n");
    printf("Booking ID: %d\n", newNode->bookingID);
}



void processBooking() {

    if (front == NULL) {
        printf("No Booking Available!\n");
        return;
    }

    struct Booking* temp = front;

    struct Movie* m = searchMovie(root, temp->movieID);

    if (m == NULL) {
        printf("Movie Not Found! Booking Rejected.\n");
    }

    else if (m->seats < temp->tickets) {
        printf("Not Enough Seats!\n");
    }

    else {

        m->seats = m->seats - temp->tickets;


        struct Undo* newNode = malloc(sizeof(struct Undo));

        newNode->movieID = temp->movieID;
        newNode->tickets = temp->tickets;
        newNode->bookingID = temp->bookingID;

        newNode->next = top;
        top = newNode;

        printf("Booking Processed Successfully!\n");
    }

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
}



void undoBooking() {

    if (top == NULL) {
        printf("Nothing to Undo!\n");
        return;
    }

    struct Undo* temp = top;

    struct Movie* m = searchMovie(root, temp->movieID);

    if (m == NULL) {
        printf("Movie Not Found!\n");
        return;
    }

    m->seats = m->seats + temp->tickets;

    printf("Booking %d Undone!\n", temp->bookingID);

    top = top->next;

    free(temp);
}



int main() {

    int choice;

    do {

        printf("\n===== MOVIE THEATER MANAGEMENT =====\n");

        printf("1. Add Customer\n");
        printf("2. Delete Customer\n");
        printf("3. Display Customers\n");
        printf("4. Add Movie\n");
        printf("5. Search Movie\n");
        printf("6. Display Movies\n");
        printf("7. Book Ticket\n");
        printf("8. Process Booking\n");
        printf("9. Undo Booking\n");
        printf("0. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addCustomer();
                break;

            case 2:
                deleteCustomer();
                break;

            case 3:
                displayCustomers();
                break;

            case 4: {

                int id, seats;
                char name[50];

                printf("Enter Movie ID: ");
                scanf("%d", &id);

                printf("Enter Movie Name: ");
                scanf(" %[^\n]", name);

                printf("Enter Seats: ");
                scanf("%d", &seats);

                if (seats <= 0) {
                    printf("Invalid Seat Quantity!\n");
                    break;
                }

                if (searchMovie(root, id) != NULL) {
                    printf("Movie ID Already Exists!\n");
                    break;
                }

                root = addMovie(root, id, name, seats);

                printf("Movie Added!\n");
                break;
            }

            case 5: {

                int id;

                printf("Enter Movie ID: ");
                scanf("%d", &id);

                struct Movie* m = searchMovie(root, id);

                if (m == NULL)
                    printf("Movie Not Found!\n");
                else
                    printf("%s - Available Seats: %d\n",
                           m->name, m->seats);

                break;
            }

            case 6:
                displayMovies(root);
                break;

            case 7:
                bookTicket();
                break;

            case 8:
                processBooking();
                break;

            case 9:
                undoBooking();
                break;

            case 0:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}
