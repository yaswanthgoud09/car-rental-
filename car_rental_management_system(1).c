#include <stdio.h>
#include <string.h>

#define MAX 5

struct Vehicle {
    int id;
    char name[30];
    char type[20];
    float rentPerDay;
    int available;              /* 1 = available, 0 = rented */
    char customer[50];
    char rentalDate[11];
    char returnDate[11];
    int rentalDays;
};

void displayVehicles(struct Vehicle v[], int n) {
    int i;
    printf("\nID\tVehicle\t\tType\t\tRate/day\tStatus\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%-15s\t%-12s\tRs.%.2f\t%s\n",
               v[i].id, v[i].name, v[i].type, v[i].rentPerDay,
               v[i].available ? "Available" : "Rented");
    }
}

int findVehicle(struct Vehicle v[], int n, int id) {
    int i;
    for (i = 0; i < n; i++)
        if (v[i].id == id) return i;
    return -1;
}

void rentVehicle(struct Vehicle v[], int n) {
    int id, index, days;
    printf("\nEnter vehicle ID to rent: ");
    scanf("%d", &id);
    index = findVehicle(v, n, id);

    if (index == -1) {
        printf("Vehicle ID not found.\n");
        return;
    }
    if (!v[index].available) {
        printf("Sorry! This vehicle is already rented.\n");
        return;
    }

    printf("Enter customer name: ");
    scanf(" %49[^\n]", v[index].customer);
    printf("Enter rental date (DD/MM/YYYY): ");
    scanf("%10s", v[index].rentalDate);
    printf("Enter number of rental days: ");
    scanf("%d", &days);

    if (days <= 0) {
        printf("Rental days must be greater than zero.\n");
        return;
    }

    v[index].rentalDays = days;
    v[index].available = 0;
    strcpy(v[index].returnDate, "Pending");
    printf("\nVehicle rented successfully!\n");
    printf("Estimated rental charge: Rs.%.2f\n",
           v[index].rentPerDay * days);
}

void returnVehicle(struct Vehicle v[], int n) {
    int id, index;
    printf("\nEnter vehicle ID to return: ");
    scanf("%d", &id);
    index = findVehicle(v, n, id);

    if (index == -1) {
        printf("Vehicle ID not found.\n");
        return;
    }
    if (v[index].available) {
        printf("This vehicle is not currently rented.\n");
        return;
    }

    printf("Enter return date (DD/MM/YYYY): ");
    scanf("%10s", v[index].returnDate);
    printf("\nVehicle returned successfully!\n");
    printf("Customer: %s\n", v[index].customer);
    printf("Rental date: %s\n", v[index].rentalDate);
    printf("Return date: %s\n", v[index].returnDate);
    printf("Rental days: %d\n", v[index].rentalDays);
    printf("Total charge: Rs.%.2f\n",
           v[index].rentPerDay * v[index].rentalDays);

    v[index].available = 1;
    v[index].customer[0] = '\0';
    v[index].rentalDate[0] = '\0';
    v[index].rentalDays = 0;
}

void showRentalDetails(struct Vehicle v[], int n) {
    int i, found = 0;
    printf("\n--- CURRENT RENTAL DETAILS ---\n");
    for (i = 0; i < n; i++) {
        if (!v[i].available) {
            found = 1;
            printf("\nVehicle ID: %d\n", v[i].id);
            printf("Vehicle: %s (%s)\n", v[i].name, v[i].type);
            printf("Customer: %s\n", v[i].customer);
            printf("Rental date: %s\n", v[i].rentalDate);
            printf("Planned days: %d\n", v[i].rentalDays);
        }
    }
    if (!found) printf("No vehicles are currently rented.\n");
}

int main(void) {
    struct Vehicle vehicles[MAX] = {
        {101, "Swift", "Hatchback", 1500.0, 1, "", "", "", 0},
        {102, "Baleno", "Hatchback", 1700.0, 1, "", "", "", 0},
        {103, "Honda City", "Sedan", 2500.0, 1, "", "", "", 0},
        {104, "Creta", "SUV", 3000.0, 1, "", "", "", 0},
        {105, "Innova", "MUV", 3500.0, 1, "", "", "", 0}
    };
    int choice;

    do {
        printf("\n===== CAR RENTAL MANAGEMENT SYSTEM =====\n");
        printf("1. Display vehicles and availability\n");
        printf("2. Rent a vehicle\n");
        printf("3. Return a vehicle\n");
        printf("4. View current rental details\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayVehicles(vehicles, MAX);
                break;
            case 2:
                rentVehicle(vehicles, MAX);
                break;
            case 3:
                returnVehicle(vehicles, MAX);
                break;
            case 4:
                showRentalDetails(vehicles, MAX);
                break;
            case 5:
                printf("Thank you for using the system!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}