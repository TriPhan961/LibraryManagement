#include "repository/CSVHandler.h"
#include "views/ConsoleUI.h"
#include <iostream>
int main(){CSVHandler data("data");try{if(!data.loadAll()){std::cerr<<"Khong the doc hoac tao cac tep CSV trong thu muc data.\n";return 1;}}catch(const std::exception& e){std::cerr<<"Du lieu CSV khong hop le: "<<e.what()<<'\n';return 1;}ConsoleUI ui(data);return ui.run();}
