#pragma once
#include "crow.h"
#include "../controllers/UserController.h"
#include "../config/Config.h"

inline void registerUserRoutes(crow::SimpleApp& app, UserController& controller) {

    CROW_ROUTE(app, "/")
    ([](const crow::request& req, crow::response& res) {
        std::string resolved = Config::resolvePath("static/index.html");
        if (resolved.empty()) {
            res.code = 404;
            res.write("UI file static/index.html not found");
            res.end();
            return;
        }
        res.set_static_file_info(resolved);
        res.end();
    });

    CROW_ROUTE(app, "/users")
        .methods(crow::HTTPMethod::Post)
        ([&](const crow::request& req) {
            return controller.create(req);
        });

    CROW_ROUTE(app, "/users")
        ([&]() {
            return controller.getAll();
        });

    CROW_ROUTE(app, "/users/<int>")
        ([&](int id) {
            return controller.getById(id);
        });

    CROW_ROUTE(app, "/users/<int>")
        .methods(crow::HTTPMethod::Put)
        ([&](const crow::request& req, int id) {
            return controller.update(req, id);
        });

    CROW_ROUTE(app, "/users/<int>")
        .methods(crow::HTTPMethod::Delete)
        ([&](int id) {
            return controller.remove(id);
        });
}
