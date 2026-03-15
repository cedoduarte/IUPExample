#include "mainwindow.h"
#include "employee.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

MainWindow *s_main_window = NULL;

void main_window_show_centered(MainWindow *main_window)
{
  IupShowXY(main_window->dialog, IUP_CENTER, IUP_CENTER);
}

int sqlite_create_and_open_db(MainWindow *main_window)
{
  main_window->db = NULL;
  if (sqlite3_open("iup_example.sqlite", &main_window->db) != SQLITE_OK)
  {
    const char *error_message = "The database cannot be opened: ";
    const char *sqlite_error_message = sqlite3_errmsg(main_window->db);
    char error_buffer[1024];
    snprintf(error_buffer, sizeof(error_buffer), "%s%s", error_message, sqlite_error_message);
    IupMessage("Error", error_buffer);
    sqlite3_close(main_window->db);
    main_window->db = NULL;
    return 0;
  }
  return 1;
}

int sqlite_create_employee_table(MainWindow *main_window)
{
  const char *sql =
    "CREATE TABLE IF NOT EXISTS employee ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "name TEXT NOT NULL,"
    "age INTEGER NOT NULL,"
    "salary REAL NOT NULL"
    ");";

  char *sqlite_error_message = 0;
  int rc = sqlite3_exec(main_window->db, sql, 0, 0, &sqlite_error_message);
  if (rc != SQLITE_OK)
  {
    char error_buffer[1024];
    snprintf(error_buffer, sizeof(error_buffer), "Error SQL: %s", sqlite_error_message);
    IupMessage("Error", error_buffer);
    sqlite3_free(sqlite_error_message);
    return 0;
  }
  return 1;
}

int main_window_init_sqlite(MainWindow *main_window)
{
  if (!sqlite_create_and_open_db(main_window))
  {
    return 0;
  }
  if (!sqlite_create_employee_table(main_window))
  {
    return 0;
  }
  return 1;
}

void main_window_init(MainWindow *main_window)
{
  if (main_window == NULL)
  {
    return;
  }

  if (!main_window_init_sqlite(main_window))
  {
    free(main_window);
    exit(EXIT_FAILURE);
    return;
  }

  main_window->lbl_title = IupLabel("Employee Records");

  main_window->lbl_name = IupLabel("Enter Name:");
  IupSetAttribute(main_window->lbl_name, "RASTERSIZE", "80x");
  IupSetAttribute(main_window->lbl_name, "ALIGNMENT", "ARIGHT:ACENTER");

  main_window->lbl_age = IupLabel("Enter Age:");
  IupSetAttribute(main_window->lbl_age, "RASTERSIZE", "80x");
  IupSetAttribute(main_window->lbl_age, "ALIGNMENT", "ARIGHT:ACENTER");

  main_window->lbl_salary = IupLabel("Enter Salary:");
  IupSetAttribute(main_window->lbl_salary, "RASTERSIZE", "80x");
  IupSetAttribute(main_window->lbl_salary, "ALIGNMENT", "ARIGHT:ACENTER");

  main_window->txt_name = IupText(NULL);
  IupSetAttribute(main_window->txt_name, "NAME", "NAME_ENTRY");
  IupSetAttribute(main_window->txt_name, "EXPAND", "HORIZONTAL");

  main_window->txt_age = IupText(NULL);
  IupSetAttribute(main_window->txt_age, "NAME", "AGE_ENTRY");
  IupSetAttribute(main_window->txt_age, "EXPAND", "HORIZONTAL");
  IupSetAttribute(main_window->txt_age, "MASK", "/d*");

  main_window->txt_salary = IupText(NULL);
  IupSetAttribute(main_window->txt_salary, "NAME", "SALARY_ENTRY");
  IupSetAttribute(main_window->txt_salary, "EXPAND", "HORIZONTAL");

  main_window->btn_insert = IupButton("Insert Record", NULL);
  IupSetAttribute(main_window->btn_insert, "PADDING", "20x5");
  IupSetCallback(main_window->btn_insert, "ACTION", (Icallback)on_btn_insert_clicked);

  main_window->table = IupMatrix(NULL);
  IupSetAttribute(main_window->table, "NAME", "EMPLOYEE_TABLE");
  IupSetAttribute(main_window->table, "NUMCOL", "4");
  IupSetAttribute(main_window->table, "NUMLIN", "0");
  IupSetAttribute(main_window->table, "0:1", "ID");
  IupSetAttribute(main_window->table, "0:2", "Name");
  IupSetAttribute(main_window->table, "0:3", "Age");
  IupSetAttribute(main_window->table, "0:4", "Salary");
  IupSetAttribute(main_window->table, "EXPAND", "YES");
  IupSetAttribute(main_window->table, "RESIZEMATRIX", "YES");
  IupSetAttribute(main_window->table, "FRAMECOLOR", "220 220 220");
  IupSetAttribute(main_window->table, "BGCOLOR", "245 245 245");
  main_window_populate_table(main_window);

  main_window->row1 = IupHbox(main_window->lbl_name, main_window->txt_name, NULL);
  main_window->row2 = IupHbox(main_window->lbl_age, main_window->txt_age, NULL);
  main_window->row3 = IupHbox(main_window->lbl_salary, main_window->txt_salary, NULL);

  IupSetAttribute(main_window->row1, "GAP", "4");
  IupSetAttribute(main_window->row2, "GAP", "4");
  IupSetAttribute(main_window->row3, "GAP", "4");

  main_window->button_area = IupHbox(IupFill(), main_window->btn_insert, NULL);
  IupSetAttribute(main_window->button_area, "MARGIN", "0x5");

  main_window->main_vbox = IupVbox(
    main_window->lbl_title,
    main_window->row1,
    main_window->row2,
    main_window->row3,
    main_window->button_area,
    main_window->table,
    NULL);

  IupSetAttribute(main_window->main_vbox, "MARGIN", "10x10");
  IupSetAttribute(main_window->main_vbox, "GAP", "2");

  main_window->dialog = IupDialog(main_window->main_vbox);
  IupSetAttribute(main_window->dialog, "TITLE", "Employee Management");
  IupSetAttribute(main_window->dialog, "MINSIZE", "450x400");
  IupSetAttribute(main_window->dialog, "BACKGROUND", "255 255 255");
}

MainWindow* main_window_new(void)
{
  MainWindow *main_window = calloc(1, sizeof *main_window);
  if (main_window == NULL)
  {
    return NULL;
  }
  main_window_init(main_window);
  return main_window;
}

int sqlite_insert_employee(sqlite3 *db, const char *name, int age, float salary)
{
  char *sql_error_message = NULL;
  char sql_insert[2048];
  snprintf(sql_insert, sizeof(sql_insert), "INSERT INTO employee (name, age, salary) VALUES ('%s',%d,%f);", name, age, salary);
  int rc = sqlite3_exec(db, sql_insert, 0, 0, &sql_error_message);
  if (rc != SQLITE_OK)
  {
    char error_buffer[1024];
    snprintf(error_buffer, sizeof(error_buffer), "Inserting error: %s", sql_error_message);
    IupMessage("Error", error_buffer);
    return 0;
  }
  else
  {
    IupMessage("Information", "Record inserted successfully.");
  }
  return 1;
}

int on_btn_insert_clicked(Ihandle *btn_self)
{
  char *name = IupGetAttribute(s_main_window->txt_name, "VALUE");
  char *age = IupGetAttribute(s_main_window->txt_age, "VALUE");
  char *salary = IupGetAttribute(s_main_window->txt_salary, "VALUE");

  if (strlen(name) == 0 || strlen(age) == 0 || strlen(salary) == 0)
  {
      IupMessage("Error", "All fields are mandatory.");
      return IUP_DEFAULT;
  }

  char *end = NULL;
  if (!sqlite_insert_employee(s_main_window->db, name, (int)strtol(age, &end, 10), strtof(salary, &end)))
  {
    return IUP_DEFAULT;
  }
  sqlite3_int64 id = sqlite3_last_insert_rowid(s_main_window->db);
  char idString[32];
  snprintf(idString, sizeof(idString), "%d", id);

  int current_row_count = IupGetInt(s_main_window->table, "NUMLIN");
  int new_row = current_row_count + 1;
  IupSetInt(s_main_window->table, "NUMLIN", new_row);

  IupSetAttributeId2(s_main_window->table, "", new_row, 1, idString);
  IupSetAttributeId2(s_main_window->table, "", new_row, 2, name);
  IupSetAttributeId2(s_main_window->table, "", new_row, 3, age);
  IupSetAttributeId2(s_main_window->table, "", new_row, 4, salary);

  // Limpiar campos
  IupSetAttribute(s_main_window->txt_name, "VALUE", "");
  IupSetAttribute(s_main_window->txt_age, "VALUE", "");
  IupSetAttribute(s_main_window->txt_salary, "VALUE", "");

  IupSetAttribute(s_main_window->table, "REDRAW", "ALL");
  IupSetFocus(s_main_window->txt_name);

  return IUP_DEFAULT;
}

void main_window_populate_table(MainWindow *main_window)
{
  sqlite3_stmt *stmt;
  const char *sql = "SELECT id, name, age, salary FROM employee";
  if (sqlite3_prepare_v2(main_window->db, sql, -1, &stmt, NULL) != SQLITE_OK)
  {
      const char *sqlite_error = sqlite3_errmsg(main_window->db);
      IupMessage("Error", sqlite_error);
      return;
  }

  EmployeeLinkedList *employee_list = calloc(1, sizeof *employee_list);

  while (sqlite3_step(stmt) == SQLITE_ROW)
  {
      int id = sqlite3_column_int(stmt, 0);
      const unsigned char *name = sqlite3_column_text(stmt, 1);
      int age = sqlite3_column_int(stmt, 2);
      float salary = sqlite3_column_double(stmt, 3);
      employee_linked_list_append(employee_list, employee_new(id, name, age, salary));
  }

  sqlite3_finalize(stmt);

  const int row_count = employee_list->length;
  IupSetInt(main_window->table, "NUMLIN", row_count);

  int index = 0;
  Employee *node = employee_list->front_node;
  while (node != NULL)
  {
    const int row = index + 1;
    char idString[32];
    char ageString[32];
    char salaryString[32];

    snprintf(idString, sizeof(idString), "%d", node->id);
    snprintf(ageString, sizeof(ageString), "%d", node->age);
    snprintf(salaryString, sizeof(salaryString), "%0.2f", node->salary);

    IupStoreAttributeId2(main_window->table, "", row, 1, idString);
    IupStoreAttributeId2(main_window->table, "", row, 2, node->name);
    IupStoreAttributeId2(main_window->table, "", row, 3, ageString);
    IupStoreAttributeId2(main_window->table, "", row, 4, salaryString);

    node = node->next_node;
    index++;
  }

  employee_linked_list_free(employee_list);
  IupSetAttribute(main_window->table, "REDRAW", "ALL");
}
