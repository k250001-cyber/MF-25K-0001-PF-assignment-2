//Momin Faisal 25k-0001
#include <stdio.h>

#define ROWS 5
#define COLS 5

int grid[ROWS][COLS] = {0};

void updateSectorStatus(int r, int c, int bit, int action) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Error: Invalid coordinates.\n");
        return;
    }
    if (bit < 0 || bit > 2) {
        printf("Error: Invalid flag (must be 0, 1, or 2).\n");
        return;
    }

    if (action == 1) {
        grid[r][c] |= (1 << bit);
        printf("Sector (%d,%d) bit %d set.\n", r, c, bit);
    } else if (action == 0) {
        grid[r][c] &= ~(1 << bit);
        printf("Sector (%d,%d) bit %d cleared.\n", r, c, bit);
    } else {
        printf("Error: Invalid action (must be 1 for set, 0 for clear).\n");
    }
}

void querySectorStatus(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        printf("Error: Invalid coordinates.\n");
        return;
    }

    int status = grid[r][c];
    
    printf("\n--- Status Report for Sector (%d, %d) ---\n", r, c);
    
    printf("Power Status:        %s\n", (status & (1 << 0)) ? "ON" : "OFF");
    printf("Overload Warning:    %s\n", (status & (1 << 1)) ? "Yes" : "Normal");
    printf("Maintenance Required: %s\n", (status & (1 << 2)) ? "Yes" : "No");
    printf("Raw Value: %d (binary: ", status);
    
    for (int i = 7; i >= 0; i--) {
        printf("%d", (status >> i) & 1);
        if(i == 4) printf(" ");
    }
    printf(")\n");
    printf("---------------------------------------\n");
}

void runSystemDiagnostic() {
    int overloadedCount = 0;
    int maintenanceCount = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (grid[r][c] & (1 << 1)) {
                overloadedCount++;
            }
            if (grid[r][c] & (1 << 2)) {
                maintenanceCount++;
            }
        }
    }

    printf("\n--- System Diagnostic Report ---\n");
    printf("Total Sectors Overloaded: %d\n", overloadedCount);
    printf("Total Sectors Needing Maintenance: %d\n", maintenanceCount);
    printf("----------------------------------\n");
}

int main() {
    int choice = 0;
    int r, c, bit, action;

    while (choice != 4) {
        printf("\n--- IESCO Grid Monitor ---\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Sector (row col): ");
                scanf("%d %d", &r, &c);
                printf("Enter Flag to change (0=Power, 1=Overload, 2=Maintenance): ");
                scanf("%d", &bit);
                printf("Enter Action (1 to Set, 0 to Clear): ");
                scanf("%d", &action);
                updateSectorStatus(r, c, bit, action);
                break;
            case 2:
                printf("Enter Sector (row col): ");
                scanf("%d %d", &r, &c);
                querySectorStatus(r, c);
                break;
            case 3:
                runSystemDiagnostic();
                break;
            case 4:
                printf("Exiting monitor.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
