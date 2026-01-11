#pragma once
#include "../models/User.h"
#include "../config/Config.h"
#include <mysql/mysql.h>
#include <vector>
#include <string>

class UserService {
public:
    MYSQL* connect() {
        std::string host = Config::get("DB_HOST");
        std::string portStr = Config::get("DB_PORT");
        std::string user = Config::get("DB_USER");
        std::string pass = Config::get("DB_PASSWORD");
        std::string db   = Config::get("DB_NAME");

        std::cout << "[DB DEBUG]"
                << " host=" << host
                << " port=" << portStr
                << " user=" << user
                << " db=" << db << std::endl;

        if (host.empty() || portStr.empty() || user.empty() || db.empty()) {
            std::cerr << "[DB ERROR] Missing environment variables" << std::endl;
            return nullptr;
        }

        int port = 0;
        try {
            port = std::stoi(portStr);
        } catch (...) {
            std::cerr << "[DB ERROR] Invalid DB_PORT: " << portStr << std::endl;
            return nullptr;
        }

        MYSQL* conn = mysql_init(nullptr);
        if (!mysql_real_connect(
            conn,
            host.c_str(),
            user.c_str(),
            pass.c_str(),
            db.c_str(),
            port,
            nullptr,
            0
        )) {
            std::cerr << "[DB ERROR] MySQL connect failed: "
                    << mysql_error(conn) << std::endl;
            return nullptr;
        }

        return conn;
    }

    User createUser(const std::string& name) {
        MYSQL* conn = connect();
        std::string query = "INSERT INTO users(name) VALUES('" + name + "')";
        mysql_query(conn, query.c_str());

        User user;
        user.id = (int)mysql_insert_id(conn);
        user.name = name;

        mysql_close(conn);
        return user;
    }

    std::vector<User> getAllUsers() {
        MYSQL* conn = connect();

        if (!conn) {
            throw std::runtime_error("Database connection failed");
        }

        std::vector<User> users;

        mysql_query(conn, "SELECT id, name FROM users");
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;

        while ((row = mysql_fetch_row(res))) {
            users.push_back({
                std::stoi(row[0]),
                row[1]
            });
        }

        mysql_free_result(res);
        mysql_close(conn);
        return users;
    }

    bool getUserById(int id, User& user) {
        MYSQL* conn = connect();
        std::string query = "SELECT id, name FROM users WHERE id=" + std::to_string(id);
        mysql_query(conn, query.c_str());

        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);

        if (!row) {
            mysql_close(conn);
            return false;
        }

        user.id = std::stoi(row[0]);
        user.name = row[1];

        mysql_free_result(res);
        mysql_close(conn);
        return true;
    }

    bool updateUser(int id, const std::string& name) {
        MYSQL* conn = connect();
        std::string query =
            "UPDATE users SET name='" + name + "' WHERE id=" + std::to_string(id);

        bool success = mysql_query(conn, query.c_str()) == 0;
        mysql_close(conn);
        return success;
    }

    bool deleteUser(int id) {
        MYSQL* conn = connect();
        std::string query =
            "DELETE FROM users WHERE id=" + std::to_string(id);

        bool success = mysql_query(conn, query.c_str()) == 0;
        mysql_close(conn);
        return success;
    }
};