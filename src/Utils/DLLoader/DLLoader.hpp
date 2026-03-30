/*
** EPITECH PROJECT, 2024
** B-OOP-400-MPL-4-1-arcade-marlon.pegahi
** File description:
** DLLoader.hpp
*/

#pragma once

#include <string>
#include <dlfcn.h>
#include <stdexcept>
#include <iostream>

namespace Utils
{
    class DLLoader
    {
    public:
        class LoaderError : public std::exception
        {
        public:
            LoaderError(const std::string &error)
            {
                _error = error;
            }

            const char *what() const noexcept override
            {
                return _error.c_str();
            }

        private:
            std::string _error;
        };

        DLLoader(const std::string &path);

        ~DLLoader();

        DLLoader(const DLLoader &) = default;

        DLLoader &operator=(const DLLoader &) = default;

        // Getters
        void *getSymbol(std::string symbol);

    private:
        std::string _path;
        void *_handle = nullptr;
    };
}
