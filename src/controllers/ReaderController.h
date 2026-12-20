#pragma once
#include "../services/ReaderService.h"
class ReaderController { ReaderService service; public: ReaderController(CSVHandler& d,bool admin):service(d,admin){} bool add(const std::string& n,const std::string& p,const std::string& e,std::string& error){return service.add(n,p,e,error);} bool update(const std::string& id,const std::string& n,const std::string& p,const std::string& e,std::string& error){return service.update(id,n,p,e,error);} bool deactivate(const std::string& id,std::string& error){return service.deactivate(id,error);} };
