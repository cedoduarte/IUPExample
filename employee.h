#ifndef EMPLOYEE_H
#define EMPLOYEE_H

typedef struct Employee
{
    int id;
    char *name;
    int age;
    float salary;
    struct Employee *next_node;
} Employee;

typedef struct EmployeeLinkedList
{
    Employee *front_node;
    Employee *back_node;
    int length;
} EmployeeLinkedList;

void employee_linked_list_append(EmployeeLinkedList *linked_list, Employee *employee);

Employee* employee_new(int id, const char *name, int age, float salary);

void employee_linked_list_free(EmployeeLinkedList *linked_list);

#endif // EMPLOYEE_H
