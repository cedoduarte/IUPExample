#include "mainwindow.h"

#include <stdlib.h>

int main(int argc, char* argv[])
{
  IupOpen(&argc, &argv);
  IupControlsOpen();
  IupSetGlobal("DEFAULTFONT", "Segoe UI, 10");
  IupSetGlobal("UTF8MODE", "YES");

  s_main_window = main_window_new();

  if (s_main_window == NULL)
  {
    return EXIT_SUCCESS;
  }

  main_window_show_centered(s_main_window);
  IupMainLoop();
  IupClose();
  free(s_main_window);
  return EXIT_SUCCESS;
}
