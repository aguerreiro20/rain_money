#ifndef UI_HPP
#define UI_HPP

#include <ncurses.h>

class Ui {
  private:
    WINDOW* window;
    int border;
    int rows;
    int cols;
  public:
    Ui();
    ~Ui();
    void display(char** matrix);
    int getRows();
    int getCols();
};

#endif // !UI_HPP
