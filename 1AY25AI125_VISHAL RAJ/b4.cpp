
#include <stdio.h>
#include <stdlib.h>

typedef enum
{
    FULL_TIME,
    CONTRACT
} EmpType;

typedef struct
{
    char name[20];
    int emp_id;
    EmpType type;

    union
    {
        float salary;

        struct
        {
            float hourly_rate;
            int hours_worked;
        } contract_info;

    } pay;

} Employee;

int main()
{
    Employee *e;
    int n, i, choice;
    float total_bill = 0, total_pay;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid number of employees");
        return 1;
    }

    e = (Employee *)malloc(n * sizeof(Employee));

    if (e == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nEnter employee name and ID: ");
        scanf("%19s %d", e[i].name, &e[i].emp_id);

        printf("Enter type (0=Full-time, 1=Contract): ");
        scanf("%d", &choice);

        if (choice != 0 && choice != 1)
        {
            printf("Invalid employee type");
            free(e);
            return 1;
        }

        e[i].type = (EmpType)choice;

        if (e[i].type == FULL_TIME)
        {
            printf("Enter monthly salary: ");
            scanf("%f", &e[i].pay.salary);
        }
        else
        {
            printf("Enter hourly rate: ");
            scanf("%f", &e[i].pay.contract_info.hourly_rate);

            printf("Enter hours worked: ");
            scanf("%d", &e[i].pay.contract_info.hours_worked);
        }
    }

    printf("\n----- EMPLOYEE PAYSLIPS -----\n");

    for (i = 0; i < n; i++)
    {
        if (e[i].type == FULL_TIME)
            total_pay = e[i].pay.salary;
        else
            total_pay = e[i].pay.contract_info.hourly_rate *
                        e[i].pay.contract_info.hours_worked;

        printf("\nEmployee Name: %s", e[i].name);
        printf("\nEmployee ID: %d", e[i].emp_id);
        printf("\nTotal Pay: %.2f\n", total_pay);

        total_bill += total_pay;
    }

    printf("\nTotal Salary Bill: %.2f\n", total_bill);

    free(e);

    return 0;
}

