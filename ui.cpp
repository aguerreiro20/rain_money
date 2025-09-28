#include "ui.hpp"
#include <cstdlib>
#include <ncurses.h>
#include <sys/ioctl.h>
#include <unistd.h>

Ui::Ui() {
	system("clear");
  initscr();
  int y;
  int x;
  getmaxyx(stdscr, x, y);
  border = 2;
  rows = x-2*border;
  cols = y-2*border;
  window = newwin(rows, cols, border, border);
}

Ui::~Ui() {
  delwin(window);
  endwin();
}

void Ui::display(char** matrix) {
  for(int i = 0; i < rows; ++i) {
    for(int j = 0 ; j < cols; ++j) {
      waddch(window, matrix[i][j]);
    }
  }
  wrefresh(window);
  wmove(window, 0, 0);
}

int Ui::getRows() {
  return rows;
}

int Ui::getCols() {
  return cols;
}
