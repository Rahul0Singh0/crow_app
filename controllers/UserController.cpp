#include "UserController.h"

crow::response UserController::create(const crow::request& req) {
    auto body = crow::json::load(req.body);
    if (!body || !body.has("name"))
        return crow::response(400, "Invalid JSON");

    auto user = service.createUser(body["name"].s());

    crow::json::wvalue res;
    res["id"] = user.id;
    res["name"] = user.name;

    return crow::response(201, res);
}

crow::response UserController::getAll() {
    crow::json::wvalue res;
    int i = 0;
    for (const auto& user : service.getAllUsers()) {
        res[i]["id"] = user.id;
        res[i]["name"] = user.name;
        i++;
    }
    return res;
}

crow::response UserController::getById(int id) {
    User user;
    if (!service.getUserById(id, user))
        return crow::response(404, "User not found");

    crow::json::wvalue res;
    res["id"] = user.id;
    res["name"] = user.name;
    return crow::response(res);
}

crow::response UserController::update(const crow::request& req, int id) {
    auto body = crow::json::load(req.body);
    if (!body || !body.has("name"))
        return crow::response(400, "Invalid JSON");

    if (!service.updateUser(id, body["name"].s()))
        return crow::response(404, "User not found");

    return crow::response(200, "User updated");
}

crow::response UserController::remove(int id) {
    if (!service.deleteUser(id))
        return crow::response(404, "User not found");

    return crow::response(200, "User deleted");
}
