#pragma once
#include <nlohmann/json.hpp>
#include <memory>
#include <vector>

using nlohmann::json;

class Resource {
    public:
        virtual json serialize();
};