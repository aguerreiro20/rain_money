#include "engine.hpp"
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <string_view>
#include <thread>
#include <time.h>
#include <sys/ioctl.h>
#include <unistd.h>

int Engine::getNotesSize() {
  return notes.size();
}

std::string_view Engine::getNote(int i) {
  return notes.at(i);
}

int alea(int denominateur) {
  return rand() % denominateur; // 0 - 9
}

// 1-10
bool proba(int numerateur, int denominateur) {
	return alea(denominateur) < numerateur;
}

char** initialiseMatrix(unsigned rows,unsigned cols){
	char** matrix = new char*[rows];
	for(unsigned i = 0 ;i<rows;++i){
		matrix[i]=new char[cols];
		for(unsigned j=0;j<cols;++j){
			matrix[i][j]=' ';
		}
	}
	return matrix;
}

void createFirstRowWithDroplets(char** matrix, unsigned rows, unsigned cols) {
// First row
	for(unsigned j=0;j<cols;++j){
		if(proba(1,10)){
			matrix[0][j]='|';
		}else{
			matrix[0][j]=' ';
		}
	}
}

void clearLine(char* line, unsigned cols) {
  for(unsigned j = 0; j < cols; ++j) {
    line[j] = ' ';
  }
}

void Engine::createMoney(char* line, unsigned cols) {
  unsigned index = alea(cols);
  std::string_view note = getNote(alea(getNotesSize()));
  if (index + note.size() < cols) {
    for (int i = 0; i < note.size(); ++i) {
      line[i+index] = note.at(i);
    }
  }
}

void Engine::createFirstRowWithMoney(char** matrix, unsigned rows, unsigned cols) {
// First row
		if(proba(3,10)){
      createMoney(matrix[0], cols);
		}
}


void Engine::rain(char** matrix, unsigned rows, unsigned cols){
  // In between
	for(unsigned i=rows-1;i>0;--i){
		for(unsigned j=0;j<cols;++j){
			matrix[i][j]=matrix[i-1][j];		
		}
	}
  clearLine(matrix[0], cols);
  createFirstRowWithMoney(matrix, rows, cols);
  //createFirstRowWithDroplets(matrix, rows, cols);
    // Last row
	for(unsigned j =0;j<cols;++j){
		if(matrix[rows-1][j] != ' '){
			matrix[rows-1][j]='_';
		}
	}
}

void freeMatrix(char** matrix, unsigned rows) {
	for(unsigned i = 0 ;i<rows;++i){
		delete [] matrix[i];
	}
	delete [] matrix;
}	

Engine::~Engine() {
  notes.clear();
}

void Engine::run() {
  srand(time(NULL));
  int rows = ui->getRows();
  int cols = ui->getCols();
	char** matrix = initialiseMatrix(rows, cols);
	for (unsigned turn=0; turn < turns; ++turn) {
		rain(matrix, rows, cols);
		ui->display(matrix);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	freeMatrix(matrix, rows);
 } 
