#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

void addPatient() {
    struct Patient p;
    FILE *fp = fopen("hospital.dat", "ab");
    if (!fp) { printf("Error opening file.\n"); return; }

    printf("Enter Patient ID: ");
    scanf("%d", &p.id);
    getchar();
    printf("Enter Name: ");
    fgets(p.name, 50, stdin);
    p.name[strcspn(p.name, "\n")] = '\0';
    printf("Enter Age: ");
    scanf("%d", &p.age);
    getchar();
    printf("Enter Disease: ");
    fgets(p.disease, 50, stdin);
    p.disease[strcspn(p.disease, "\n")] = '\0';

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("Patient added successfully!\n");
}

void displayPatients() {
    struct Patient p;
    FILE *fp = fopen("hospital.dat", "rb");
    if (!fp) { printf("No records found.\n"); return; }

    printf("\n--- Patient Records ---\n");
    while (fread(&p, sizeof(p), 1, fp)) {
        printf("ID: %d | Name: %s | Age: %d | Disease: %s\n", 
               p.id, p.name, p.age, p.disease);
    }
    fclose(fp);
}

void searchPatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("hospital.dat", "rb");
    if (!fp) { printf("No records found.\n"); return; }

    printf("Enter Patient ID to Search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("Found -> ID: %d | Name: %s | Age: %d | Disease: %s\n", 
                   p.id, p.name, p.age, p.disease);
            found = 1;
            break;
        }
    }
    if (!found) printf("Patient not found.\n");
    fclose(fp);
}

void updatePatient() {
    int id, found = 0;
    struct Patient p;
    FILE *fp = fopen("hospital.dat", "rb+");
    if (!fp) { printf("No records found.\n"); return; }

    printf("Enter Patient ID to Update: ");
    scanf("%d", &id);
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("Enter New Name: ");
            getchar();
            fgets(p.name, 50, stdin);
            p.name[strcspn(p.name, "\n")] = '\0';
            printf("Enter New Age: ");
            scanf("%d", &p.age);
            getchar();
            printf("Enter New Disease: ");
            fgets(p.disease, 50, stdin);
            p.disease[strcspn(p.disease, "\n")] = '\0';

            fseek(fp, -sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);
            found = 1;
            printf("Patient updated successfully!\n");
            break;
        }
    }
    if (!found) printf("Patient not found.\n");
    fclose(fp);
}

void deletePatient() {
    int id;
    struct Patient p;
    FILE *fp = fopen("hospital.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp) { printf("No records found.\n"); return; }

    printf("Enter Patient ID to Delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id != id) {
            fwrite(&p, sizeof(p), 1, temp);
        }
    }
    fclose(fp);
    fclose(temp);
    remove("hospital.dat");
    rename("temp.dat", "hospital.dat");
    printf("Patient deleted (if existed).\n");
}

int main() {
    int choice;
    do {
        printf("\n--- Hospital Management System ---\n");
        printf("1. Add Patient\n");
        printf("2. Display All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient\n");
        printf("5. Delete Patient\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
