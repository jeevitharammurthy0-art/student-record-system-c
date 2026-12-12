#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

typedef struct {
    int roll;
    char name[50];
    float marks;
} Student;

void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("File-ஐ திறக்க முடியவில்லை!\n");
        return;
    }

    Student s;
    printf("\nRoll Number: ");
    scanf("%d", &s.roll);
    getchar(); // newline character-ஐ clear செய்ய

    printf("Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // trailing newline நீக்க

    printf("Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("மாணவர் விவரம் வெற்றிகரமாக சேர்க்கப்பட்டது!\n");
}

void viewStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nஎந்த மாணவர் விவரமும் இல்லை அல்லது file இன்னும் உருவாகவில்லை.\n");
        return;
    }

    Student s;
    int count = 0;
    printf("\n--- அனைத்து மாணவர்கள் பட்டியல் ---\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("Roll: %d | Name: %-20s | Marks: %.2f\n", s.roll, s.name, s.marks);
        count++;
    }
    if (count == 0) {
        printf("Records எதுவும் இல்லை.\n");
    }
    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nFile கிடைக்கவில்லை!\n");
        return;
    }

    int targetRoll, found = 0;
    printf("\nதேட வேண்டிய Roll Number-ஐ உள்ளிடவும்: ");
    scanf("%d", &targetRoll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == targetRoll) {
            printf("\nமாணவர் கிடைத்தார்!\n");
            printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Roll Number %d கொண்ட மாணவர் இல்லை.\n", targetRoll);
    }
    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("\nFile கிடைக்கவில்லை!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("\nTemporary file உருவாக்க முடியவில்லை!\n");
        fclose(fp);
        return;
    }

    int targetRoll, deleted = 0;
    printf("\nநீக்க வேண்டிய Roll Number-ஐ உள்ளிடவும்: ");
    scanf("%d", &targetRoll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == targetRoll) {
            deleted = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (deleted) {
        printf("Roll Number %d விவரம் நீக்கப்பட்டது!\n", targetRoll);
    } else {
        printf("Roll Number %d கண்டுபிடிக்க முடியவில்லை.\n", targetRoll);
    }
}

int main() {
    int choice;
    do {
        printf("\n==============================\n");
        printf("Student Record Management\n");
        printf("==============================\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by Roll\n");
        printf("4. Delete Student by Roll\n");
        printf("5. Exit\n");
        printf("தேர்வு (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("வெளியேறுகிறது...\n"); break;
            default: printf("தவறான தேர்வு! மீண்டும் முயற்சிக்கவும்.\n");
        }
    } while (choice != 5);

    return 0;
}
