#pragma once
#include "crow.h"
#include "../services/UserService.h"

class UserController {
private:
    UserService& service;

public:
    UserController(UserService& service) : service(service) {}

    crow::response create(const crow::request& req);
    crow::response getAll();
    crow::response getById(int id);
    crow::response update(const crow::request& req, int id);
    crow::response remove(int id);
};
