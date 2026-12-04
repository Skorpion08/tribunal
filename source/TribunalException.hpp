#ifndef TRIBUNAL_EXCEPTION_HPP
#define TRIBUNAL_EXCEPTION_HPP

// Custom exception to preserve log category information when throwing

#include <SDL3/SDL_log.h>

#include <stdexcept>
#include <string>

class TribunalException : public std::runtime_error
{
public:
    TribunalException(SDL_LogCategory _category, const std::string& _message) : category(_category), std::runtime_error(_message.c_str()) {}

    SDL_LogCategory GetCategory() const { return category; }

private:
    SDL_LogCategory category;
};

#endif // TRIBUNAL_EXCEPTION_HPP