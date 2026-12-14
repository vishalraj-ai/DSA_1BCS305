#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll_no;
    char name[20];
    float marks;
};

int main()
{
    struct Student *ptr;
    int n, i, choice;
    float sum = 0, avg;
    int max = 0;

    printf("Enter number of students: ");
    scanf("%d", &n);

    ptr = (struct Student *)malloc(n * sizeof(struct Student));

    if (ptr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nEnter roll, name, marks: ");
        scanf("%d %19s %f",
              &(ptr+i)->roll_no,
              (ptr+i)->name,
              &(ptr+i)->marks);
    }

    for (i = 0; i < n; i++)
    {
        sum += (ptr+i)->marks;

        if ((ptr+i)->marks > (ptr+max)->marks)
            max = i;
    }

    avg = sum / n;

    printf("\nAverage marks: %.2f", avg);

    printf("\nTopper: %s (Roll %d, Marks %.2f)",
           (ptr+max)->name,
           (ptr+max)->roll_no,
           (ptr+max)->marks);

    printf("\n\nAdd 2 more students? (1=Yes, 0=No): ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        struct Student *temp;

        temp = (struct Student *)realloc(
            ptr, (n+2) * sizeof(struct Student));

        if (temp == NULL)
        {
            printf("Memory reallocation failed");
            free(ptr);
            return 1;
        }

        ptr = temp;

        for (i = n; i < n+2; i++)
        {
            printf("\nEnter roll, name, marks: ");
            scanf("%d %19s %f",
                  &(ptr+i)->roll_no,
                  (ptr+i)->name,
                  &(ptr+i)->marks);
        }

        n = n + 2;
        sum = 0;

        for (i = 0; i < n; i++)
            sum += (ptr+i)->marks;

        avg = sum / n;

        printf("\nUpdated average marks: %.2f", avg);
    }

    free(ptr);

    return 0;
}
