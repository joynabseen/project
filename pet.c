#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PETS 100

typedef struct {
    int id;
    char name[31];
    char category[21];
    int age;
    char owner[31];
    int checkup;
    int vaccine;
    int hotel;
    int hotelDays;
    int grooming;
    float bill;
    int active;
} Pet;

Pet pets[MAX_PETS];
int petCount = 0;
int nextID = 1;

// --------------------- FILE HANDLING ---------------------

void saveToFile() {
    FILE *fp = fopen("pets.txt", "w");
    if (!fp) {
        printf("Error saving file!\n");
        return;
    }
    for (int i = 0; i < petCount; i++) {
        if (pets[i].active) {
            fprintf(fp, "%d %s %s %d %s %d %d %d %d %d %f %d\n",
                    pets[i].id, pets[i].name, pets[i].category,
                    pets[i].age, pets[i].owner,
                    pets[i].checkup, pets[i].vaccine,
                    pets[i].hotel, pets[i].hotelDays,
                    pets[i].grooming, pets[i].bill,
                    pets[i].active);
        }
    }
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("pets.txt", "r");
    if (!fp) return;

    while (fscanf(fp, "%d %30s %20s %d %30s %d %d %d %d %d %f %d",
                  &pets[petCount].id, pets[petCount].name, pets[petCount].category,
                  &pets[petCount].age, pets[petCount].owner,
                  &pets[petCount].checkup, &pets[petCount].vaccine,
                  &pets[petCount].hotel, &pets[petCount].hotelDays,
                  &pets[petCount].grooming, &pets[petCount].bill,
                  &pets[petCount].active) != EOF) {

        if (pets[petCount].id >= nextID)
            nextID = pets[petCount].id + 1;
        petCount++;
    }
    fclose(fp);
}

// ---------------------- ADD PET -----------------------

void addPet() {
    if (petCount >= MAX_PETS) {
        printf("Storage full!\n");
        return;
    }

    Pet p;
    p.id = nextID++;
    p.active = 1;

    printf("Enter Pet Name: ");
    scanf("%s", p.name);

    printf("Enter Category (Dog/Cat/etc): ");
    scanf("%s", p.category);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Owner Name: ");
    scanf("%s", p.owner);

    printf("Checkup (1=Yes 0=No): ");
    scanf("%d", &p.checkup);

    printf("Vaccine (1=Yes 0=No): ");
    scanf("%d", &p.vaccine);

    printf("Hotel Service (1=Yes 0=No): ");
    scanf("%d", &p.hotel);

    if (p.hotel == 1) {
        printf("Number of Hotel Days: ");
        scanf("%d", &p.hotelDays);
    } else {
        p.hotelDays = 0;
    }

    printf("Grooming (1=Yes 0=No): ");
    scanf("%d", &p.grooming);

    // Billing calculation
    p.bill = 0;
    if (p.checkup)  p.bill += 500;
    if (p.vaccine)  p.bill += 800;
    if (p.hotel)    p.bill += p.hotelDays * 300;
    if (p.grooming) p.bill += 400;

    pets[petCount++] = p;

    saveToFile();

    printf("\nPet added successfully!\n");
}

// ---------------------- VIEW PETS ----------------------

void viewPets() {
    printf("\n----- PET LIST -----\n");
    for (int i = 0; i < petCount; i++) {
        if (pets[i].active) {
            printf("\nID: %d\nName: %s\nCategory: %s\nAge: %d\nOwner: %s\n",
                   pets[i].id, pets[i].name, pets[i].category,
                   pets[i].age, pets[i].owner);
            printf("Checkup: %d\nVaccine: %d\nHotel: %d (%d days)\n",
                   pets[i].checkup, pets[i].vaccine, pets[i].hotel, pets[i].hotelDays);
            printf("Grooming: %d\nTotal Bill: %.2f\n", pets[i].grooming, pets[i].bill);
            printf("-----------------------------\n");
        }
    }
}

// ---------------------- SEARCH PET ----------------------

void searchPet() {
    int id;
    printf("Enter Pet ID: ");
    scanf("%d", &id);

    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].active) {
            printf("\nPet Found!\n");
            printf("Name: %s\nCategory: %s\nAge: %d\nOwner: %s\nBill: %.2f\n",
                   pets[i].name, pets[i].category, pets[i].age,
                   pets[i].owner, pets[i].bill);
            return;
        }
    }
    printf("Pet not found!\n");
}

// ---------------------- UPDATE PET ----------------------

void updatePet() {
    int id;
    printf("Enter Pet ID to Update: ");
    scanf("%d", &id);

    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].active) {
            printf("Enter New Age: ");
            scanf("%d", &pets[i].age);

            printf("Grooming (1=Yes 0=No): ");
            scanf("%d", &pets[i].grooming);

            // Recalculate bill
            pets[i].bill = 0;
            if (pets[i].checkup)  pets[i].bill += 500;
            if (pets[i].vaccine)  pets[i].bill += 800;
            if (pets[i].hotel)    pets[i].bill += pets[i].hotelDays * 300;
            if (pets[i].grooming) pets[i].bill += 400;

            saveToFile();

            printf("Pet updated!\n");
            return;
        }
    }
    printf("Pet not found!\n");
}

// ---------------------- DELETE PET ----------------------

void deletePet() {
    int id;
    printf("Enter Pet ID to Delete: ");
    scanf("%d", &id);

    for (int i = 0; i < petCount; i++) {
        if (pets[i].id == id && pets[i].active) {
            pets[i].active = 0;
            saveToFile();
            printf("Pet deleted!\n");
            return;
        }
    }
    printf("Pet not found!\n");
}

// ---------------------- MAIN MENU ----------------------

int main() {
    loadFromFile();

    int choice;
    while (1) {
        printf("\n----- PET MANAGEMENT SYSTEM -----\n");
        printf("1. Add Pet\n");
        printf("2. View All Pets\n");
        printf("3. Search Pet\n");
        printf("4. Update Pet\n");
        printf("5. Delete Pet\n");
        printf("6. Exit\n");
        printf("Choose Option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPet(); break;
            case 2: viewPets(); break;
            case 3: searchPet(); break;
            case 4: updatePet(); break;
            case 5: deletePet(); break;
            case 6: saveToFile(); exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
