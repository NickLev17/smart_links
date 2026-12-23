#pragma once
#include <string>
#include <chrono>
#include <map>

struct Context
{
     std::string uri;
     std::chrono::system_clock::time_point now;
     std::string ip;
     std::string geo;
     std::string ua;
     std::map<std::string, std::string> headers;
};