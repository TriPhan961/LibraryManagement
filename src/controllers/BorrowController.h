#pragma once
#include "../services/BorrowService.h"
class BorrowController { BorrowService service; public: BorrowController(CSVHandler& d,bool admin):service(d,admin){} bool borrow(const std::string& reader,const std::string& book,std::string& error){return service.borrow(reader,book,error);} bool giveBack(const std::string& id,std::string& error){return service.giveBack(id,error);} };
