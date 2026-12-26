#include "FileHelper.h"
#include <filesystem>
std::string FileHelper::applicationDataDirectory()
{
    std::filesystem::create_directories("data");
    return "data";
}
