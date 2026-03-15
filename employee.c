#include "employee.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void employee_linked_list_append(EmployeeLinkedList *linked_list, Employee *employee)
{
  if (linked_list == NULL)
  {
    return;
  }
  if (linked_list->back_node == NULL)
  {
    linked_list->front_node = employee;
    linked_list->back_node = employee;
    linked_list->length = 1;
  }
  else
  {
    linked_list->back_node->next_node = employee;
    linked_list->back_node = employee;
    linked_list->length++;
  }
}

Employee* employee_new(int id, const char *name, int age, float salary)
{
  Employee *new_employee = calloc(1, sizeof *new_employee);

  if (new_employee == NULL)
  {
    return NULL;
  }

  new_employee->id = id;
  new_employee->name = strdup(name);

  if (new_employee->name == NULL)
  {
    free(new_employee);
    return NULL;
  }

  new_employee->age = age;
  new_employee->salary = salary;
  new_employee->next_node = NULL;
  return new_employee;
}

void employee_linked_list_free(EmployeeLinkedList *linked_list)
{
  if (linked_list == NULL)
  {
    return;
  }
  Employee *node = linked_list->front_node;
  while (node != NULL)
  {
    Employee *next_node = node->next_node;
    free(node->name);
    free(node);
    node = next_node;
  }
  free(linked_list);
}
