#pragma once
#include "../repository/CSVHandler.h"
class ReaderService { CSVHandler& data; bool librarian; std::string makeId()const; public: ReaderService(CSVHandler& d,bool admin):data(d),librarian(admin){} const LinkedList<Reader>& all()const{return data.readers;} bool add(const std::string&,const std::string&,const std::string&,std::string&); bool update(const std::string&,const std::string&,const std::string&,const std::string&,std::string&); bool deactivate(const std::string&,std::string&); };
