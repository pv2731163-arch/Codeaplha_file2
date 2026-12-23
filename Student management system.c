
#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int id;
    char name[50];
    float marks;
};

void addStudent()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "ab");

    if(fp == NULL)
    {
        printf("File error!");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Student added successfully!\n");
}

void displayStudent()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("\nID\tName\t\tMarks\n");

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("%d\t%-15s %.2f\n",
               s.id, s.name, s.marks);
    }

    fclose(fp);
}

void searchStudent()
{
    struct Student s;
    FILE *fp;
    int id, found = 0;

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Student not found!\n");

    fclose(fp);
}

void updateStudent()
{
    struct Student s;
    FILE *fp;
    int id, found = 0;

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    fp = fopen("students.dat", "rb+");

    if(fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
        {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    if(found)
        printf("Record updated successfully!\n");
    else
        printf("Student not found!\n");

    fclose(fp);
}

void deleteStudent()
{
    struct Student s;
    FILE *fp, *temp;
    int id, found = 0;

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    fp = fopen("students.dat", "rb");

    if(fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if(temp == NULL)
    {
        fclose(fp);
        printf("File error!\n");
        return;
    }

    while(fread(&s, sizeof(s), 1, fp) == 1)
    {
        if(s.id == id)
            found = 1;
        else
            fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(found)
    {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        printf("Record deleted successfully!\n");
    }
    else
    {
        remove("temp.dat");
        printf("Student not found!\n");
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");

        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudent();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("Thank you!");
                break;

            default:
                printf("Invalid choice!");
        }

    } while(choice != 6);

    return 0;
}
