#include "engine.hpp"
#include <iostream>

void help() {
	std::cout<<"You need to specify the number of seconds as first parameter"<<std::endl;
}

int main(int argc, char** args){
  if (argc<2) {
		help();
		exit(0);
	}
  Ui* ui = new Ui();
  Engine* engine = new Engine((strtol(args[1], (char **) NULL, 10)) * 10, ui);
  engine->run();
  delete ui;
  delete engine;
	return 0;
}
