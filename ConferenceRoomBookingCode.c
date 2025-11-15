//Conference Room Booking Code
#include <stdio.h>
#include <string.h>
#include <ctype.h>
int AdminPin = 3652;
struct Avail {
    int startHour[10];
    int booked[10];
};
struct Room {
    int bnum;
    int roomID;
    struct Avail avail;
};
struct Room r[300];
char *buildings[] = {"AB1", "AB2", "LHC"};
int indexer = 0;


void AddRoom() {
    int p;
    printf("Enter Admin Pin to continue this task: \n");
    scanf("%d", &p);

    if (p == AdminPin) {
        char bgot[9];
        printf("Enter Building Name: \n");
        scanf("%s", bgot);

        for (int i = 0; bgot[i]; i++) {
            bgot[i] = toupper(bgot[i]);
        }

        int f = 0;
        int bindex;

        for (int i = 0; i < 3; i++) {
            if (strcmp(bgot, buildings[i]) == 0) {
                f = 1;
                bindex = i;
                break;
            }
        }

        if (f) {
            int rgot;
            printf("Enter Room ID: \n");
            scanf("%d", &rgot);

            for (int i = 0; i < indexer; i++) {
                if (r[i].bnum == bindex && r[i].roomID == rgot) {
                    printf("Room ID %d already exists in building %s.\n", rgot, buildings[bindex]);
                    return;
                }
            }

            r[indexer].bnum = bindex;
            r[indexer].roomID = rgot;
            for (int i = 8, j = 0; i <= 16; i++, j++) {
                r[indexer].avail.startHour[j] = i;
                r[indexer].avail.booked[j] = 0;
            }
            indexer++;
            printf("Room ID %d added successfully to building %s.\n", rgot, buildings[bindex]);
        } else {
            printf("Given Building Doesn't Exist.\n");
        }
    } else {
        printf("The pin is wrong. Sorry, you are not authorized to carry out this task.\n");
    }
}

void RemoveRoom() {
    int p;
    printf("Enter Admin Pin to continue this task: \n");
    scanf("%d", &p);

    if (p == AdminPin) {
        char bgot[9];
        printf("Enter Building Name: \n");
        scanf("%s", bgot);

        for (int i = 0; bgot[i]; i++) {
            bgot[i] = toupper(bgot[i]);
        }

        int f = 0;
        int bindex;

        for (int i = 0; i < 3; i++) {
            if (strcmp(bgot, buildings[i]) == 0) {
                f = 1;
                bindex = i;
                break;
            }
        }

        if (f) {
            int roomID;
            printf("Enter Room ID to remove: ");
            scanf("%d", &roomID);

            for (int i = 0; i < indexer; i++) {
                if (r[i].roomID == roomID && r[i].bnum == bindex) {
                    for (int j = i; j < indexer - 1; j++) {
                        r[j] = r[j + 1];
                    }
                    indexer--;
                    printf("Room ID %d removed successfully from building %s.\n", roomID, buildings[bindex]);
                    return;
                }
            }
            printf("Room ID %d not found in building %s.\n", roomID, buildings[bindex]);
        } else {
            printf("Given Building Doesn't Exist.\n");
        }
    } else {
        printf("The pin is wrong. Sorry, you are not authorized to carry out this task.\n");
    }
}

void ReserveRoom() {
    char bgot[9];
    printf("Enter Building Name: \n");
    scanf("%s", bgot);

    for (int i = 0; bgot[i]; i++) {
        bgot[i] = toupper(bgot[i]);
    }

    int f = 0;
    int bindex;

    for (int i = 0; i < 3; i++) {
        if (strcmp(bgot, buildings[i]) == 0) {
            f = 1;
            bindex = i;
            break;
        }
    }

    if (f) {
        int rgot;
        printf("Enter Room ID: \n");
        scanf("%d", &rgot);
        int q = 0;

        for (int i = 0; i < indexer; i++) {
            if (r[i].bnum == bindex && r[i].roomID == rgot) {
                q = 1;
                int sh;
                printf("Enter start hour of event in 24hr format (8-16): \n");
                scanf("%d", &sh);

                if (sh < 8 || sh > 17) {
                    printf("Invalid hour. Please enter a valid hour between 8 and 17.\n");
                    return;
                }

                if (!r[i].avail.booked[sh - 8]) {
                    r[i].avail.booked[sh - 8] = 1;
                    printf("Room reserved successfully.\n");
                } else {
                    printf("Sorry, the entered timeslot is currently already reserved.\n");
                }
                return;
            }
        }
        if (q == 0) {
            printf("Sorry, the entered room does not exist.\n");
        }
    } else {
        printf("Given Building Doesn't Exist.\n");
    }
}

void CancelRoom() {
    char bgot[9];
    printf("Enter Building Name: \n");
    scanf("%s", bgot);

    for (int i = 0; bgot[i]; i++) {
        bgot[i] = toupper(bgot[i]);
    }

    int f = 0;
    int bindex;

    for (int i = 0; i < 3; i++) {
        if (strcmp(bgot, buildings[i]) == 0) {
            f = 1;
            bindex = i;
            break;
        }
    }

    if (f) {
        int rgot;
        printf("Enter Room ID: \n");
        scanf("%d", &rgot);
        int q = 0;

        for (int i = 0; i < indexer; i++) {
            if (r[i].bnum == bindex && r[i].roomID == rgot) {
                q = 1;
                int sh;
                printf("Enter start hour of event in 24hr format (8-16): \n");
                scanf("%d", &sh);

                if (sh < 8 || sh > 17) {
                    printf("Invalid hour. Please enter a valid hour between 8 and 16.\n");
                    return;
                }

                if (r[i].avail.booked[sh - 8]) {
                    r[i].avail.booked[sh - 8] = 0;
                    printf("Room reservation cancelled successfully.\n");
                } else {
                    printf("Sorry, the entered timeslot has not been reserved yet.\n");
                }
                return;
            }
        }
        if (q == 0) {
            printf("Sorry, the entered room does not exist.\n");
        }
    } else {
        printf("Given Building Doesn't Exist.\n");
    }
}

void DisplayRooms(int bindex) {
    for (int i = 0; i < indexer; i++) {
        if (r[i].bnum == bindex) {
            printf("%d\t", r[i].roomID);
        }
    }
    printf("\n");
}

void DisplayAvailable(int bindex) {
    printf("Building: %s\n", buildings[bindex]);
    printf("Room ID\t");
    for (int i = 0; i < 10; i++) {
        printf("%d:00-%d:00\t", 8 + i, 9 + i);
    }
    printf("\n");
    for (int i = 0; i < indexer; i++) {
        if (r[i].bnum == bindex) {
            printf("%d\t", r[i].roomID);
            for (int j = 0; j < 10; j++) {
                printf("%d\t\t", r[i].avail.booked[j]);
            }
            printf("\n");
        }
    }
}

void Processor(int c) {
    if (c == 1) {
        AddRoom();
    } else if (c == 2) {
        RemoveRoom();
    } else if (c == 3) {
        ReserveRoom();
    } else if (c == 4) {
        CancelRoom();
    } else if (c == 5) {
    for (int i = 0; i < 3; i++) {
        printf("Building: %s\n", buildings[i]);
        DisplayRooms(i);
    }
}
     else if (c == 6) {
        char bgot[9];
        printf("Enter Building Name: \n");
        scanf("%s", bgot);
        for (int i = 0; bgot[i]; i++) {
            bgot[i] = toupper(bgot[i]);
        }
        int f = 0;
        int bindex;
        for (int i = 0; i < 3; i++) {
            if (strcmp(bgot, buildings[i]) == 0) {
                f = 1;
                bindex = i;
                break;
            }
        }
        if (f) {
            DisplayAvailable(bindex);
        } else {
            printf("Given Building Doesn't Exist.\n");
        }
    } else {
        printf("Invalid Choice Given.\n");
    }
}

int main() {
    int c;
    int truth = 1;

    while (truth == 1) {
        printf("Here is the Menu: 1. Add Room\t2. Remove Room\t3. Reserve Room\n4. Cancel Room\t5. Display Rooms\t6. Display Available Rooms\n");
        printf("Enter number corresponding to task: ");
        scanf("%d", &c);
        Processor(c);
        printf("Task Successfully completed.\n");
        printf("Continue? Press 1. Else press any other key: ");
        scanf("%d", &truth);
        if(truth!=1){
            printf("Are you sure you want to exit? 1 for 'No', Any Other Key for 'Yes': ");
            scanf("%d",&truth);
        }
        
    }

    printf("Have a nice day.\n");
    return 0;
}
