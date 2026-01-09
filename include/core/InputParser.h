#pragma once
#include <string>
#include "core/Models.h"

class InputParser {
public:
    static ProblemInstance parseFromJsonFile(const std::string& filePath);
};