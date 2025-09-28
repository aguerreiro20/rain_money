#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "ui.hpp"
#include <string>
#include <string_view>
#include <vector>

class Engine {
  private:
    unsigned turns;
    Ui* ui;
    std::vector<std::string> notes;
  public:
    ~Engine();
    Engine(unsigned pTurns, Ui* pUi): turns(pTurns), ui(pUi) {
      notes.push_back("[=(1$)=]");
      notes.push_back("[=(2$)=]");
      notes.push_back("[=(5$)=]");
      notes.push_back("[=(10$)=]");
      notes.push_back("[=(20$)=]");
      notes.push_back("[=(50$)=]");
      notes.push_back("[=(100$)=]");
      notes.push_back("[=(200$)=]");
      notes.push_back("[=(500$)=]");
    }
    void run();
    int getNotesSize();
    std::string_view getNote(int i);
    void createMoney(char* line, unsigned cols);
    void createFirstRowWithMoney(char** matrix, unsigned rows, unsigned cols);
    void rain(char** matrix, unsigned rows, unsigned cols);
};

#endif // !ENGINE_HPP
