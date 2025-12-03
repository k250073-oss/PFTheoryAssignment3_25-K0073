#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[20];
    char regDate[11];
    char dob[11];
    char interest[20];
};

void load(char *f, struct Student **a, int *c)
{
    FILE *fp = fopen(f, "rb");
    if (fp == NULL)
    {
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    *c = fileSize / sizeof(struct Student);
    *a = (struct Student *)malloc(fileSize);

    if (*a == NULL)
    {
        *c = 0;
        fclose(fp);
        return;
    }

    fread(*a, sizeof(struct Student), *c, fp);
    fclose(fp);
}

void save(char *f, struct Student *a, int c)
{
    FILE *fp = fopen(f, "wb");
    if (fp == NULL)
    {
        return;
    }
    fwrite(a, sizeof(struct Student), c, fp);
    fclose(fp);
}

void view(struct Student *a, int c)
{
    if (c == 0)
    {
        printf("No registrations found.\n");
        return;
    }

    printf("\n--- All Student Registrations (%d) ---\n", c);
    printf("%-5s %-30s %-10s %-10s\n", "ID", "Name", "Batch", "Membership");
    printf("------------------------------------------------------------\n");
    int i;
    for (i = 0; i < c; i++)
    {
        printf("%-5d %-30s %-10s %-10s\n", a[i].studentID, a[i].fullName, a[i].batch, a[i].membershipType);
    }
    printf("------------------------------------------------------------\n\n");
}

void registerNew(struct Student **a, int *c)
{
    struct Student s;
    printf("\nEnter Student ID: ");
    scanf("%d", &s.studentID);
    int i;
    for (i = 0; i < *c; i++)
    {
        if ((*a)[i].studentID == s.studentID)
        {
            printf("ID already exists. Registration failed.\n");
            return;
        }
    }

    printf("Enter Full Name: ");
    scanf(" %99[^\n]", s.fullName);
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf(" %19[^\n]", s.batch);
    printf("Enter Membership Type (IEEE/ACM): ");
    scanf(" %19[^\n]", s.membershipType);
    printf("Enter Registration Date (YYYY-MM-DD): ");
    scanf(" %10s", s.regDate);
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    scanf(" %10s", s.dob);
    printf("Enter Interest (IEEE/ACM/Both): ");
    scanf(" %19[^\n]", s.interest);

    (*c)++;
    *a = (struct Student *)realloc(*a, *c * sizeof(struct Student));

    if (*a == NULL)
    {
        printf("Memory allocation failed.\n");
        (*c)--;
        return;
    }

    (*a)[*c - 1] = s;
    printf("Student registered successfully.\n");
}

int main()
{
    struct Student *students = NULL;
    int count = 0;
    char filename[] = "members.dat";
    int choice;

    load(filename, &students, &count);

    do
    {
        printf("1. Register Student\n");
        printf("2. View All Registrations\n");
        printf("3. Exit and Save\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        while (getchar() != '\n');

        switch (choice)
        {
        case 1:
            registerNew(&students, &count);
            break;
        case 2:
            view(students, count);
            break;
        case 3:
            save(filename, students, count);
            printf("Database saved. Exiting program.\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3);

    if (students != NULL)
    {
        free(students);
    }

    return 0;
}
