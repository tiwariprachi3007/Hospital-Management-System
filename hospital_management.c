#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

// Function to clear input buffer
void clearBuffer() {
    while (getchar() != '\n');
}

// Add Patient
void addPatient(FILE *fp) {
    struct Patient p;

    printf("\n--- Add New Patient ---\n");

    printf("Enter Patient ID: ");
    scanf("%d", &p.id);
    clearBuffer();

    printf("Enter Full Name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;

    printf("Enter Age: ");
    scanf("%d", &p.age);
    clearBuffer();

    printf("Enter Disease/Condition: ");
    fgets(p.disease, sizeof(p.disease), stdin);
    p.disease[strcspn(p.disease, "\n")] = 0;

    fseek(fp, 0, SEEK_END);
    fwrite(&p, sizeof(struct Patient), 1, fp);

    printf("\n✅ Patient '%s' added successfully!\n", p.name);
}

// Display Patients
void displayPatients(FILE *fp) {
    struct Patient p;
    rewind(fp);

    printf("\n--- Patient Records ---\n");

    if (feof(fp)) {
        printf("No records found.\n");
        return;
    }

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        printf("\n-----------------------------\n");
        printf("ID      : %d\n", p.id);
        printf("Name    : %s\n", p.name);
        printf("Age     : %d\n", p.age);
        printf("Disease : %s\n", p.disease);
    }
}

// Search Patient
void searchPatient(FILE *fp) {
    struct Patient p;
    int id, found = 0;

    printf("\nEnter Patient ID to search: ");
    scanf("%d", &id);

    rewind(fp);

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        if (p.id == id) {
            printf("\n✅ Patient Found!\n");
            printf("-----------------------------\n");
            printf("Name    : %s\n", p.name);
            printf("Age     : %d\n", p.age);
            printf("Disease : %s\n", p.disease);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n❌ No patient found with ID %d\n", id);
    }
}

// Update Patient (FIXED)
FILE* updatePatient(FILE *fp) {
    struct Patient p;
    int id, found = 0;

    FILE *temp = fopen("temp.dat", "wb");

    printf("\nEnter Patient ID to update: ");
    scanf("%d", &id);
    clearBuffer();

    rewind(fp);

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        if (p.id == id) {
            printf("\n--- Updating Patient ---\n");

            printf("Enter New Name: ");
            fgets(p.name, sizeof(p.name), stdin);
            p.name[strcspn(p.name, "\n")] = 0;

            printf("Enter New Age: ");
            scanf("%d", &p.age);
            clearBuffer();

            printf("Enter New Disease: ");
            fgets(p.disease, sizeof(p.disease), stdin);
            p.disease[strcspn(p.disease, "\n")] = 0;

            found = 1;
        }
        fwrite(&p, sizeof(struct Patient), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("hospital.dat");
    rename("temp.dat", "hospital.dat");

    fp = fopen("hospital.dat", "rb+");

    if (found)
        printf("\n✅ Patient updated successfully!\n");
    else
        printf("\n❌ Patient not found.\n");

    return fp; // IMPORTANT FIX
}

// Delete Patient (FIXED)
FILE* deletePatient(FILE *fp) {
    struct Patient p;
    int id, found = 0;

    FILE *temp = fopen("temp.dat", "wb");

    printf("\nEnter Patient ID to delete: ");
    scanf("%d", &id);

    rewind(fp);

    while (fread(&p, sizeof(struct Patient), 1, fp)) {
        if (p.id == id) {
            found = 1;
            continue;
        }
        fwrite(&p, sizeof(struct Patient), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("hospital.dat");
    rename("temp.dat", "hospital.dat");

    fp = fopen("hospital.dat", "rb+");

    if (found)
        printf("\n🗑️ Patient deleted successfully!\n");
    else
        printf("\n❌ Patient not found.\n");

    return fp; // IMPORTANT FIX
}

int main() {
    FILE *fp;
    int choice;

    fp = fopen("hospital.dat", "rb+");
    if (!fp) {
        fp = fopen("hospital.dat", "wb+");
        if (!fp) {
            printf("Error opening file!\n");
            return 1;
        }
    }

    do {
        printf("\n=================================\n");
        printf(" 🏥 Hospital Management System\n");
        printf("=================================\n");
        printf("1. Add Patient\n");
        printf("2. Display Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient\n");
        printf("5. Delete Patient\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(fp); break;
            case 2: displayPatients(fp); break;
            case 3: searchPatient(fp); break;
            case 4: fp = updatePatient(fp); break;
            case 5: fp = deletePatient(fp); break;
            case 6: printf("\n👋 Thank you! Exiting system...\n"); break;
            default: printf("\n⚠️ Invalid choice. Try again.\n");
        }

    } while (choice != 6);

    fclose(fp);
    return 0;
}
