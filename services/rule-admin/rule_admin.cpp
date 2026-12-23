#include "httplib.h"
#include <sqlite3.h>
#include <string>

int main() {
    sqlite3* db = nullptr;
    sqlite3_open("rules.db", &db);          
    sqlite3_exec(db, "CREATE TABLE IF NOT EXISTS rules(id INTEGER PRIMARY KEY, "
                     "name TEXT, enabled INTEGER)", nullptr, nullptr, nullptr);

    httplib::Server svr;

    svr.Post("/rule", [&](const httplib::Request& req, httplib::Response& res) {
        sqlite3_stmt* st = nullptr;
        sqlite3_prepare_v2(db, "INSERT INTO rules(name,enabled) VALUES(?,1)", -1, &st, nullptr);
        sqlite3_bind_text(st, 1, req.body.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(st);
        sqlite3_finalize(st);
        res.status = 201;
    });

    svr.Get("/rule", [&](const httplib::Request&, httplib::Response& res) {
        sqlite3_stmt* st = nullptr;
        std::string out;
        sqlite3_prepare_v2(db, "SELECT id,name,enabled FROM rules", -1, &st, nullptr);
        while (sqlite3_step(st) == SQLITE_ROW) {
            out += std::to_string(sqlite3_column_int(st,0)) + ":" +
                   reinterpret_cast<const char*>(sqlite3_column_text(st,1)) + " ";
        }
        sqlite3_finalize(st);
        res.set_content(out, "text/plain");
    });

    svr.Post("/rule/disable", [&](const httplib::Request& req, httplib::Response& res) {
        int id = std::stoi(req.get_param_value("id"));
        sqlite3_exec(db, ("UPDATE rules SET enabled=0 WHERE id=" + std::to_string(id)).c_str(),
                     nullptr, nullptr, nullptr);
        res.status = 200;
    });

    svr.listen("0.0.0.0", 8081);
}