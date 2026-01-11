#include "crow.h"
#include "routes/UserRoutes.h"
#include "services/UserService.h"
#include "controllers/UserController.h"

int main() {
    crow::SimpleApp app;

    UserService userService;
    UserController userController(userService);

    registerUserRoutes(app, userController);

    app.port(18080).multithreaded().run();
}