#pragma once
#include <mysqlx/xdevapi.h>
#include "../config/Config.h"

class Database {
public:
    static mysqlx::Session getSession() {
        return mysqlx::Session(
            Config::get("DB_HOST"),
            std::stoi(Config::get("DB_PORT")),
            Config::get("DB_USER"),
            Config::get("DB_PASSWORD"),
            Config::get("DB_NAME")
        );
    }
};