#pragma once
#include <stdexcept>
#include <string>

namespace uin {

    class PosteIndisponibleException : 
    public std::runtime_error {
        public:
        explicit
        PosteIndisponibleException(const 
        std::string& message)
        : std::runtime_error(message)
        {}
    };

    class PosteDejaExistantException :
    public std::runtime_error {
        public:
        explicit
        PosteDejaExistantException(const
            std::string& message)
            : std::runtime_error(message)
            {}
        };
}