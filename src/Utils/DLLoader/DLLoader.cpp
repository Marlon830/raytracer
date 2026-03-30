/*
** EPITECH PROJECT, 2023
** B-OOP-400-MPL-4-1-raytracer-marlon.pegahi
** File description:
** DLLoader.cpp
*/

#include "DLLoader.hpp"


Utils::DLLoader::DLLoader(const std::string &path)
{
    this->_handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!this->_handle)
    {
        throw LoaderError(dlerror());
    }
    this->_path = path;
}

Utils::DLLoader::~DLLoader()
{
    if (this->_handle)
    {
        dlclose(this->_handle);
        this->_handle = nullptr;
    }
}

void *Utils::DLLoader::getSymbol(std::string symbol)
{
    dlerror(); // Clear any existing error
    void *sym = dlsym(this->_handle, symbol.c_str());
    const char *dlsym_error = dlerror();
    if (dlsym_error)
    {
        throw LoaderError(dlsym_error);
    }
    return sym;
}
