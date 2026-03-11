#pragma once
#include <unistd.h>
#include <fstream>
#include "json.hpp"

struct JsonParse
{
    JsonParse(const std::string &json_path)
    {
        if (access(json_path.c_str(), 0) != -1)
        {
            std::fstream fs(json_path);
            fs >> m_json;
        }
        else
        {
            std::string error;
            error = error + json_path + " is not exist!!!";
            throw std::runtime_error(error);
        }
    }
    std::vector<JsonParse> get_child(const std::string &key)
    {
        std::vector<JsonParse> res;
        auto array = m_json[key];
        for (auto it = array.begin(); it != array.end(); ++it)
        {
            res.push_back(createParse(*it));
        }
        return res;
    }

    inline auto get(const std::string &name)
    {
        return m_json[name];
    }

    template <typename T>
    inline T get(const std::string &name)
    {
        return m_json[name].get<T>();
    }

    auto operator[](const std::string &name)
    {
        return m_json[name];
    }

private:
    JsonParse() = default;

    JsonParse createParse(nlohmann::json json)
    {
        JsonParse parse;
        parse.m_json = json;
        return parse;
    }

    nlohmann::json m_json;
};
