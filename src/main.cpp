
#include "sonic/Game.h"

#include "sonic/resource_loader.hpp"

int main() {
    return Game::RunGameWithSfmlBackend(loadResources);
}