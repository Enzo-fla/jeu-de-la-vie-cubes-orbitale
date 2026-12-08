#pragma once

#include <map>
#include <string>
#include <vector>

#include "Pattern.h"

class PatternLibrary {
public:
    PatternLibrary();
    const Pattern& get(const std::string& name) const;
    const std::vector<std::string>& names() const;

private:
    void add(const std::string& name, std::vector<std::string> rows);

    std::map<std::string, Pattern> patterns_;
    std::vector<std::string> order_;
};
