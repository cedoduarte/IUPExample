#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <iup.h>
#include <iupcontrols.h>
#include <sqlite3.h>

typedef struct MainWindow
{
    Ihandle *lbl_title;
    Ihandle *lbl_name;
    Ihandle *lbl_age;
    Ihandle *lbl_salary;
    Ihandle *txt_name;
    Ihandle *txt_age;
    Ihandle *txt_salary;
    Ihandle *btn_insert;
    Ihandle *table;
    Ihandle *row1;
    Ihandle *row2;
    Ihandle *row3;
    Ihandle *button_area;
    Ihandle *main_vbox;
    Ihandle *dialog;
    sqlite3 *db;
} MainWindow;

extern MainWindow *s_main_window;

MainWindow* main_window_new(void);

void main_window_init(MainWindow *main_window);

int sqlite_insert_employee(sqlite3 *db, const char *name, int age, float salary);

int sqlite_create_and_open_db(MainWindow *main_window);

int sqlite_create_employee_table(MainWindow *main_window);

int main_window_init_sqlite(MainWindow *main_window);

void main_window_show_centered(MainWindow *main_window);

int on_btn_insert_clicked(Ihandle *btn_self);

void main_window_populate_table(MainWindow *main_window);

#endif // MAINWINDOW_H
