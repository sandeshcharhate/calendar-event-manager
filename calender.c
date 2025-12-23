#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Event {
    int day;
    int month;
    int year;
    char description[100];
};
int getDayOfWeek(int day, int month, int year) {
    if (month < 3) {
        month += 12;
        year--;
    }
    int k = year % 100;
    int j = year / 100;

    int dayOfWeek = ((day + 13 * (month + 1) / 5 + k + k / 4 + j / 4 - 2 * j) % 7) + 1;

      return (dayOfWeek + 5) % 7 + 1;
}

void displayCalendar(int month, int year, struct Event *events, int numEvents) {
    printf("Calendar for %d/%d\n", month, year);

      int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[2] = 29;
    }
    char *monthNames[] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

  
    printf(" Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");
    int dayOfWeek = getDayOfWeek(1, month, year);

    int i,day;
    for (i = 1; i < dayOfWeek; i++) {
        printf("     ");
    }

      for ( day = 1; day <= daysInMonth[month]; day++) {
        int eventFound = 0; 

  
        for (i = 0; i < numEvents; i++) {
            if (events[i].day == day && events[i].month == month && events[i].year == year) {
                printf("%4d*", day); 
                eventFound = 1;      
                break;
            }
        }
        if (!eventFound) {
            printf("%4d ", day);
        }

        if ((dayOfWeek + day - 1) % 7 == 0) {
            printf("\n");
        }
    }

    printf("\n");
}

int compareEvents(const void *a, const void *b) {
    struct Event *eventA = (struct Event *)a;
    struct Event *eventB = (struct Event *)b;


    if (eventA->year != eventB->year) {
        return eventA->year - eventB->year;
    }
    if (eventA->month != eventB->month) {
        return eventA->month - eventB->month;
    }
    return eventA->day - eventB->day;
}

void addEvent(struct Event *events, int *numEvents) {

    if (*numEvents < 100) {
        printf("Enter event details (DD MM YYYY Description): ");
        scanf("%d %d %d", &events[*numEvents].day, &events[*numEvents].month, &events[*numEvents].year);

        printf("Enter description about event: ");
        scanf(" %[^\n]", events[*numEvents].description);

        (*numEvents)++;
        qsort(events, *numEvents, sizeof(struct Event), compareEvents);

        printf("Event added successfully.\n");
    } else {
        printf("Cannot add more events. Calendar is full.\n");
    }
}

void deleteEvent(struct Event *events, int *numEvents, int day, int month, int year) {

    int i,j;
    for (i = 0; i < *numEvents; i++) {
        if (events[i].day == day && events[i].month == month && events[i].year == year) {
            for (j = i; j < *numEvents - 1; j++) {
                events[j] = events[j + 1];
            }
            (*numEvents)--;
            printf("Event deleted successfully.\n");


            i--;
            return;
        }
    }
    printf("Event not found.\n");
}


void remindEvents(struct Event *events, int numEvents, int currentDay, int currentMonth, int currentYear) {

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int i,c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("Upcoming Events:\n");

    int currentDate = currentYear * 10000 + currentMonth * 100 + currentDay;

    for (i = 0; i < numEvents; i++) {
       
        int eventDate = events[i].year * 10000 + events[i].month * 100 + events[i].day;
    
        int daysRemaining;

        if (eventDate > currentDate) {
 
            daysRemaining = eventDate - currentDate;
        } else if (eventDate == currentDate) {
    
            daysRemaining = 0;
        } else {
            int daysInCurrentMonth = daysInMonth[currentMonth];

            if ((currentYear % 4 == 0 && currentYear % 100 != 0) || (currentYear % 400 == 0)) {
                daysInCurrentMonth = 29;
            }

            daysRemaining = (daysInCurrentMonth - currentDay + 1) + events[i].day;
        }

       
        printf("Event: %s, Date: %02d/%02d/%04d, Days Remaining: %d\n",
               events[i].description, events[i].day, events[i].month, events[i].year, daysRemaining);
    }
}

void saveToFile(struct Event *events, int numEvents) {
 
    FILE *file = fopen("calendar_data.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fprintf(file, "%d\n", numEvents);
    int i;
    for (i = 0; i < numEvents; i++) {
        fprintf(file, "%d %d %d %s\n", events[i].day, events[i].month, events[i].year, events[i].description);
    }

    fclose(file);
    printf("Calendar data saved to file.\n");
}


void loadFromFile(struct Event *events, int *numEvents) {

    FILE *file = fopen("calendar_data.txt", "r");
    if (file == NULL) {
        printf("No saved calendar data found.\n");
        return;
    }

    fscanf(file, "%d", numEvents);
    int i;
    for (i = 0; i < *numEvents; i++) {
        fscanf(file, "%d %d %d %[^\n]", &events[i].day, &events[i].month, &events[i].year, events[i].description);
    }

    fclose(file);
    printf("Calendar data loaded from file.\n");
}

int main() {
    struct Event events[100]; 
    int numEvents = 0;

   
    loadFromFile(events, &numEvents);

    int choice;
    do {
        // Display menu to the user
        printf("\n1. Display Calendar\n");
        printf("2. Add Event\n");
        printf("3. Delete Event\n");
        printf("4. Remind Events\n");
        printf("5. Save and Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
         int month, year;
         int delDay, delMonth, delYear;
         int currentDay, currentMonth, currentYear;

        switch (choice) {
            case 1:
          
               
                printf("Enter month and year (MM YYYY): ");
                if (scanf("%d %d", &month, &year) != 2 || month < 1 || month > 12 || year < 0) {
                    printf("Invalid input. Please enter a valid month (1-12) and year (>= 0).\n");
                    
                    while (getchar() != '\n');
                    continue; 
                }
                displayCalendar(month, year, events, numEvents);
                break;

            case 2:
               
                addEvent(events, &numEvents);
                break;

            case 3:
             
                
                printf("Enter date to delete (DD MM YYYY): ");
                scanf("%d %d %d", &delDay, &delMonth, &delYear);
                deleteEvent(events, &numEvents, delDay, delMonth, delYear);
                break;

            case 4:
             
                
                printf("Enter current date (DD MM YYYY): ");
                scanf("%d %d %d", &currentDay, &currentMonth, &currentYear);
                remindEvents(events, numEvents, currentDay, currentMonth, currentYear);
                break;

            case 5:
        
                saveToFile(events, numEvents);
                printf("Calendar saved. Exiting...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
