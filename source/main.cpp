#include <SDL3/SDL_main.h>
#include <SDL3/SDL_log.h>

#include "Tribunal.hpp"
#include "TribunalException.hpp"

int main(int argc, char *argv[])
{
    try
    {
        Tribunal app;
        app.Run();
    }
    catch(const TribunalException& e)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Critical exception caught! %s", e.what());
        return 1;
    }

    return 0;
}