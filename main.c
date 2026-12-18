#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_SLOTS 10

typedef enum
{
    BIKE = 1,
    CAR,
    TRUCK
} VehicleType;

typedef struct Vehicle
{
    char plate_number[20];
    VehicleType type;
    time_t entry_time;
    int ticket_id;
    struct Vehicle *next;
} Vehicle;

typedef struct
{
    int slot_id;
    VehicleType category;
    int is_occupied;
    Vehicle *parked_vehicle;
} ParkingSlot;

typedef struct
{
    Vehicle *front;
    Vehicle *rear;
    int count;
} Queue;

ParkingSlot slots[TOTAL_SLOTS];
Queue waiting = {NULL, NULL, 0};

int next_ticket = 1001;

/* Convert time into Indian Standard Time (IST) */
void formatDateTime(time_t value, char result[], size_t size)
{
    time_t ist_time = value + (5 * 3600) + (30 * 60);
    struct tm *time_info = gmtime(&ist_time);

    if(time_info != NULL)
    {
        strftime(result, size, "%d-%m-%Y %H:%M:%S", time_info);
    }
    else
    {
        strcpy(result, "Unknown");
    }
}

/* Vehicle name */
const char *getTypeName(VehicleType type)
{
    switch(type)
    {
        case BIKE: return "Bike";
        case CAR: return "Car";
        case TRUCK: return "Truck";
        default: return "Unknown";
    }
}

/* Parking rates */
double getRate(VehicleType type)
{
    switch(type)
    {
        case BIKE: return 2.0;
        case CAR: return 5.0;
        case TRUCK: return 10.0;
        default: return 0.0;
    }
}

/* Save vehicle entry history */
void saveEntry(Vehicle *v)
{
    FILE *fp = fopen("vehicles.txt", "a");

    if(fp == NULL)
    {
        perror("File opening error");
        return;
    }

    char entry_date[50];
    formatDateTime(v->entry_time, entry_date, sizeof(entry_date));

    fprintf(fp,
        "Ticket: %d | Plate: %s | Type: %s | Entry Date & Time: %s IST\n",
        v->ticket_id, v->plate_number, getTypeName(v->type), entry_date);

    fclose(fp);
}

/* Save vehicle exit history */
void saveExit(Vehicle *v, int slot, int hours,
              double amount, time_t exit_time)
{
    FILE *fp = fopen("parking_history.txt", "a");

    if(fp == NULL)
    {
        perror("File opening error");
        return;
    }

    char entry_date[50];
    char exit_date[50];

    formatDateTime(v->entry_time, entry_date, sizeof(entry_date));
    formatDateTime(exit_time, exit_date, sizeof(exit_date));

    fprintf(fp,
        "Ticket: %d | Plate: %s | Type: %s | Slot: %d | Entry: %s IST | Exit: %s IST | Hours: %d | Amount: Rs. %.2f\n",
        v->ticket_id, v->plate_number, getTypeName(v->type), slot,
        entry_date, exit_date, hours, amount);

    fclose(fp);
}

/* Save all current parking data */
void save_data(void)
{
    FILE *fp = fopen("parking.txt", "w");

    if(fp == NULL)
    {
        perror("File opening failed");
        return;
    }

    fprintf(fp, "%d %d\n", next_ticket, waiting.count);

    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        Vehicle *v = slots[i].parked_vehicle;

        if(v != NULL)
        {
            fprintf(fp, "%d %d %d %s %d %ld %d\n",
                slots[i].slot_id, slots[i].category,
                slots[i].is_occupied, v->plate_number,
                v->type, (long)v->entry_time, v->ticket_id);
        }
        else
        {
            fprintf(fp, "%d %d %d - 0 0 0\n",
                slots[i].slot_id, slots[i].category,
                slots[i].is_occupied);
        }
    }

    Vehicle *temp = waiting.front;
    while(temp != NULL)
    {
        fprintf(fp, "%s %d\n", temp->plate_number, temp->type);
        temp = temp->next;
    }

    fclose(fp);
    printf("Parking data saved successfully.\n");
}

/* Load previous parking data */
void load_data(void)
{
    FILE *fp = fopen("parking.txt", "r");

    if(fp == NULL)
    {
        printf("No previous parking data found.\n");
        return;
    }

    int queue_count;

    if(fscanf(fp, "%d %d", &next_ticket, &queue_count) != 2 ||
       queue_count < 0)
    {
        printf("Invalid parking data file.\n");
        fclose(fp);
        return;
    }

    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        int id, category, occupied, type, ticket;
        long entry;
        char plate[20];

        if(fscanf(fp, "%d %d %d %19s %d %ld %d",
            &id, &category, &occupied, plate, &type, &entry, &ticket) != 7)
        {
            printf("Error reading parking slot data.\n");
            fclose(fp);
            return;
        }

        if(id < 1 || id > TOTAL_SLOTS ||
           occupied < 0 || occupied > 1 ||
           category < BIKE || category > TRUCK)
        {
            printf("Invalid slot information.\n");
            fclose(fp);
            return;
        }

        slots[id - 1].slot_id = id;
        slots[id - 1].category = (VehicleType)category;
        slots[id - 1].is_occupied = occupied;
        slots[id - 1].parked_vehicle = NULL;

        if(occupied)
        {
            if(type < BIKE || type > TRUCK)
            {
                printf("Invalid vehicle type.\n");
                fclose(fp);
                return;
            }

            Vehicle *v = malloc(sizeof(Vehicle));
            if(v == NULL)
            {
                printf("Memory allocation failed.\n");
                fclose(fp);
                return;
            }

            strcpy(v->plate_number, plate);
            v->type = (VehicleType)type;
            v->entry_time = (time_t)entry;
            v->ticket_id = ticket;
            v->next = NULL;
            slots[id - 1].parked_vehicle = v;
        }
    }

    for(int i = 0; i < queue_count; i++)
    {
        char plate[20];
        int type;

        if(fscanf(fp, "%19s %d", plate, &type) != 2)
        {
            printf("Error reading waiting queue.\n");
            break;
        }

        if(type < BIKE || type > TRUCK)
            continue;

        Vehicle *v = malloc(sizeof(Vehicle));
        if(v == NULL)
        {
            printf("Memory allocation failed.\n");
            break;
        }

        strcpy(v->plate_number, plate);
        v->type = (VehicleType)type;
        v->entry_time = 0;
        v->ticket_id = 0;
        v->next = NULL;

        if(waiting.rear == NULL)
        {
            waiting.front = waiting.rear = v;
        }
        else
        {
            waiting.rear->next = v;
            waiting.rear = v;
        }

        waiting.count++;
    }

    fclose(fp);
    printf("Previous parking data restored successfully.\n");
}

/* View file records */
void viewFile(void)
{
    FILE *fp;
    char line[300];
    int choice;

    printf("\n1. Vehicle Entry Records\n");
    printf("2. Parking Exit History\n");
    printf("Enter choice: ");

    if(scanf("%d", &choice) != 1)
        return;

    if(choice == 1)
        fp = fopen("vehicles.txt", "r");
    else if(choice == 2)
        fp = fopen("parking_history.txt", "r");
    else
    {
        printf("Invalid choice!\n");
        return;
    }

    if(fp == NULL)
    {
        printf("File not found or no records available!\n");
        return;
    }

    printf("\n======= FILE RECORDS =======\n");
    while(fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);

    fclose(fp);
    printf("\n============================\n");
}

/* Find free slot */
int findFreeSlot(VehicleType type)
{
    int start, end;

    if(type == BIKE)
    {
        start = 0;
        end = 4;
    }
    else if(type == CAR)
    {
        start = 4;
        end = 8;
    }
    else
    {
        start = 8;
        end = 10;
    }

    for(int i = start; i < end; i++)
    {
        if(slots[i].is_occupied == 0)
            return i;
    }

    return -1;
}

/* Create vehicle */
Vehicle *createVehicle(char plate[], VehicleType type)
{
    Vehicle *v = malloc(sizeof(Vehicle));
    if(v == NULL)
        return NULL;

    strcpy(v->plate_number, plate);
    v->type = type;
    v->entry_time = 0;
    v->ticket_id = 0;
    v->next = NULL;

    return v;
}

/* Queue insertion */
void enqueue(Vehicle *v)
{
    v->next = NULL;

    if(waiting.rear == NULL)
        waiting.front = waiting.rear = v;
    else
    {
        waiting.rear->next = v;
        waiting.rear = v;
    }

    waiting.count++;
}

/* Remove first matching vehicle */
Vehicle *dequeue(VehicleType type)
{
    Vehicle *temp = waiting.front;
    Vehicle *prev = NULL;

    while(temp != NULL && temp->type != type)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
        return NULL;

    if(prev == NULL)
        waiting.front = temp->next;
    else
        prev->next = temp->next;

    if(waiting.rear == temp)
        waiting.rear = prev;

    temp->next = NULL;
    waiting.count--;

    return temp;
}

/* Park vehicle */
void parkVehicle(Vehicle *v, int index)
{
    v->entry_time = time(NULL);
    v->ticket_id = next_ticket++;

    slots[index].is_occupied = 1;
    slots[index].parked_vehicle = v;

    char entry_date[50];
    formatDateTime(v->entry_time, entry_date, sizeof(entry_date));

    printf("\nVehicle Parked Successfully!\n");
    printf("Ticket ID: %d\n", v->ticket_id);
    printf("Plate No : %s\n", v->plate_number);
    printf("Type     : %s\n", getTypeName(v->type));
    printf("Slot No  : %d\n", slots[index].slot_id);
    printf("Entry Date & Time: %s IST\n", entry_date);

    saveEntry(v);
    save_data();
}

/* Vehicle entry */
void vehicleEntry(void)
{
    char plate[20];
    int choice;

    printf("\n1. Bike\n2. Car\n3. Truck\n");
    printf("Enter vehicle type: ");

    if(scanf("%d", &choice) != 1)
        return;

    if(choice < 1 || choice > 3)
    {
        printf("Invalid vehicle type!\n");
        return;
    }

    printf("Enter plate number: ");
    if(scanf("%19s", plate) != 1)
        return;

    Vehicle *v = createVehicle(plate, (VehicleType)choice);
    if(v == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    int index = findFreeSlot(v->type);

    if(index != -1)
        parkVehicle(v, index);
    else
    {
        enqueue(v);
        printf("Parking Full!\n");
        printf("Vehicle added to waiting queue.\n");
        printf("Queue Position: %d\n", waiting.count);
        save_data();
    }
}

/* Vehicle exit */
void vehicleExit(void)
{
    int ticket;

    printf("Enter Ticket ID: ");
    if(scanf("%d", &ticket) != 1)
        return;

    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        Vehicle *v = slots[i].parked_vehicle;

        if(slots[i].is_occupied && v != NULL && v->ticket_id == ticket)
        {
            time_t exit_time = time(NULL);
            double seconds = difftime(exit_time, v->entry_time);
            int hours = (int)(seconds / 3600);

            if(seconds > hours * 3600)
                hours++;
            if(hours < 1)
                hours = 1;

            double amount = hours * getRate(v->type);

            char entry_date[50];
            char exit_date[50];

            formatDateTime(v->entry_time, entry_date, sizeof(entry_date));
            formatDateTime(exit_time, exit_date, sizeof(exit_date));

            printf("\n====== PARKING RECEIPT ======\n");
            printf("Ticket ID : %d\n", v->ticket_id);
            printf("Plate No  : %s\n", v->plate_number);
            printf("Type      : %s\n", getTypeName(v->type));
            printf("Slot No   : %d\n", slots[i].slot_id);
            printf("Entry Date & Time: %s IST\n", entry_date);
            printf("Exit Date & Time : %s IST\n", exit_date);
            printf("Hours     : %d\n", hours);
            printf("Rate      : Rs. %.2f\n", getRate(v->type));
            printf("Amount    : Rs. %.2f\n", amount);
            printf("=============================\n");

            saveExit(v, slots[i].slot_id, hours, amount, exit_time);

            VehicleType type = v->type;
            free(v);

            slots[i].parked_vehicle = NULL;
            slots[i].is_occupied = 0;

            printf("Slot is now available.\n");

            /* Assign waiting vehicle */
            Vehicle *next = dequeue(type);
            if(next != NULL)
            {
                printf("Assigning waiting vehicle...\n");
                parkVehicle(next, i);
            }

            save_data();
            return;
        }
    }

    printf("Invalid Ticket ID!\n");
}

/* Display parking status */
void displayStatus(void)
{
    printf("\n====== PARKING STATUS ======\n");

    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        printf("Slot %d (%s): ", slots[i].slot_id,
               getTypeName(slots[i].category));

        if(slots[i].is_occupied)
            printf("Occupied - %s\n", slots[i].parked_vehicle->plate_number);
        else
            printf("Available\n");
    }

    printf("\nWaiting Queue:\n");
    Vehicle *temp = waiting.front;

    if(temp == NULL)
        printf("Queue Empty\n");

    while(temp != NULL)
    {
        printf("%s - %s\n", temp->plate_number, getTypeName(temp->type));
        temp = temp->next;
    }
}

/* Initialize slots */
void initializeSlots(void)
{
    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        slots[i].slot_id = i + 1;
        slots[i].is_occupied = 0;
        slots[i].parked_vehicle = NULL;

        if(i < 4)
            slots[i].category = BIKE;
        else if(i < 8)
            slots[i].category = CAR;
        else
            slots[i].category = TRUCK;
    }
}

/* Free allocated memory */
void cleanup(void)
{
    for(int i = 0; i < TOTAL_SLOTS; i++)
    {
        free(slots[i].parked_vehicle);
        slots[i].parked_vehicle = NULL;
    }

    Vehicle *temp = waiting.front;
    while(temp != NULL)
    {
        Vehicle *next = temp->next;
        free(temp);
        temp = next;
    }

    waiting.front = waiting.rear = NULL;
    waiting.count = 0;
}

/* Main function */
int main(void)
{
    int choice;

    initializeSlots();

    /* Restore previously saved data */
    load_data();

    do
    {
        printf("\n===== PARKING MANAGEMENT SYSTEM =====\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit\n");
        printf("3. Display Parking Status\n");
        printf("4. View File Records\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
            break;

        switch(choice)
        {
            case 1: vehicleEntry(); break;
            case 2: vehicleExit(); break;
            case 3: displayStatus(); break;
            case 4: viewFile(); break;
            case 5:
                save_data();
                cleanup();
                printf("Thank You!\n");
                break;
            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    if(choice != 5)
        cleanup();

    return 0;
}
