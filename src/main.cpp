#include "app.h"

#include <spdlog/spdlog.h>

using namespace Engine;

int main() {
    spdlog::info("Starting engine...");

    App app{};

    app.run(1280, 720, "Engine");

    spdlog::info("Shutting down...");

    return 0;
}

