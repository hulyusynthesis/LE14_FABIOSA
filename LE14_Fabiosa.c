#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int idNumber;
    char completeName[100];
    char section[50];
};

void addStudentRecord();
void displayStudentRecords();

int main() {
    int choice;
    
    printf("\n=== STUDENT RECORDS MANAGEMENT SYSTEM ===\n");
    
    do {
        printf("\n1. Add Student Record\n");
        printf("2. Display All Student Records\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch(choice) {
            case 1:
                addStudentRecord();
                break;
            case 2:
                displayStudentRecords();
                break;
            case 3:
                printf("\nThank you for using the system!\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 3);
    
    return 0;
}

void addStudentRecord() {
    struct Student student;
    char continueChoice;
    FILE *file;
    
    do {
        printf("\n______\n");
        
        printf("Enter Student Number: ");
        scanf("%d", &student.idNumber);
        getchar(); // Clear newline character
        
        printf("Enter Complete Name: ");
        fgets(student.completeName, sizeof(student.completeName), stdin);
        student.completeName[strcspn(student.completeName, "\n")] = 0;
        
        printf("Enter Section: ");
        fgets(student.section, sizeof(student.section), stdin);
        student.section[strcspn(student.section, "\n")] = 0;
        
        file = fopen("student_records.txt", "a");
        
        if(file == NULL) {
            printf("Error opening file!\n");
            return;
        }
        
         fprintf(file, "%d,%s,%s\n", student.idNumber, student.completeName, student.section);
        
        fclose(file);
        
        printf("\nRecord added and saved successfully.\n");
        printf("______\n");
        
        printf("Add another student? [Enter 1 for Yes, 0 for No]: ");
        scanf(" %c", &continueChoice);
        getchar(); 

    } while(continueChoice == '1');
    
    printf("\nAll student records have been saved.\n");
}

void displayStudentRecords() {
    FILE *file;
    struct Student student;
    char line[200];
    
    printf("\n=== STUDENT RECORDS ===\n");
    
    file = fopen("student_records.txt", "r");
    
    if(file == NULL) {
        printf("No student records found or error opening file.\n");
        return;
    }
    
     printf("\nID Number\tComplete Name\t\tSection\n");
    printf("---------\t-------------\t\t-------\n");
    
    while(fgets(line, sizeof(line), file)) {
        if(sscanf(line, "%d,%99[^,],%49[^\n]", &student.idNumber, student.completeName, student.section) == 3) {
            printf("%d\t\t%s\t\t%s\n", student.idNumber, student.completeName, student.section);
        }
    }
    
    fclose(file);
    
    printf("\nEnd of records.\n");
}