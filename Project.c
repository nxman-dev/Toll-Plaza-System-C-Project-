#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

// Global variables
float totalRevenue = 0;
int totalVehicles = 0;
int totalViolators = 0;

// Function Prototypes
void displayHeader();
float getBaseRate(int choice);
float calculateFinalBill(float baseRate, int hasMTag);
void printReceipt(int choice, float base, float bill, int mTagStatus);
void saveReportToFile(int dayNumber); 

int main() {
    int choice, hasMTag, dayNumber;
    float baseRate, finalBill;

    displayHeader();
    
    // Ask for the day number at the very beginning
    printf("Enter Shift Day Number (e.g., 1, 2, 3): ");
    scanf("%d", &dayNumber);

    while (1) {
        printf("\n--- NEW VEHICLE IN LANE ---\n");
        printf("1. Car / Jeep / Taxi (Class 1)\n");
        printf("2. Wagon (Class 2)\n");
        printf("3. Bus (Class 3)\n");
        printf("4. 2-Axle Truck (Class 4)\n");
        printf("5. Emergency / Police (Exempt)\n");
        printf("6. END SHIFT & GENERATE REPORT\n");
        printf("Enter Choice (1-6): ");
        scanf("%d", &choice);

        if (choice == 6) break; 
        
        if (choice < 1 || choice > 5) {
            printf("Invalid selection! Try again.\n");
            continue;
        }

        if (choice == 5) {
            printf(">>> EMERGENCY VEHICLE DETECTED. Fee: Rs. 0\n");
            totalVehicles++;
            continue;
        }

        printf("Does vehicle have a valid M-Tag? (1 for YES, 0 for NO): ");
        scanf("%d", &hasMTag);

        baseRate = getBaseRate(choice);
        finalBill = calculateFinalBill(baseRate, hasMTag);
        printReceipt(choice, baseRate, finalBill, hasMTag);

        totalRevenue += finalBill;
        totalVehicles++;
        if (hasMTag == 0) totalViolators++;
    }

    saveReportToFile(dayNumber); 
    return 0;
}


void saveReportToFile(int dayNumber) {
    char filename[30];
    

    sprintf(filename, "Day%d.txt", dayNumber);

    FILE *fptr;
    fptr = fopen(filename, "w"); 

    if (fptr == NULL) {
        printf("Error creating the file!\n");
        return;
    }

    fprintf(fptr, "##########################################\n");
    fprintf(fptr, "       TOLL PLAZA REPORT - DAY %d         \n", dayNumber);
    fprintf(fptr, "##########################################\n");
    fprintf(fptr, "Total Vehicles: %d\n", totalVehicles);
    fprintf(fptr, "Total Violators: %d\n", totalViolators);
    fprintf(fptr, "Total Revenue: Rs. %.2f\n", totalRevenue);
    fprintf(fptr, "##########################################\n");

    fclose(fptr); 
    printf("\nShift data saved to %s successfully!\n", filename);
}

// (The rest of your helper functions like displayHeader, getBaseRate, etc. remain the same)
void displayHeader() {
    printf("\n==========================================");
    printf("\n   PAKISTAN MOTORWAY SMART TOLL SYSTEM   ");
    printf("\n==========================================\n");
}

float getBaseRate(int choice) {
    switch (choice) {
        case 1: return 1330.0;
        case 2: return 2240.0;
        case 3: return 3130.0;
        case 4: return 4460.0;
        default: return 0.0;
    }
}

float calculateFinalBill(float baseRate, int hasMTag) {
    return (hasMTag == 1) ? baseRate : (baseRate * 1.50);
}

void printReceipt(int choice, float base, float bill, int mTagStatus) {
    printf("\n----------- TOLL RECEIPT -----------");
    printf("\nTOTAL PAID: Rs. %.2f\n", bill);
}
